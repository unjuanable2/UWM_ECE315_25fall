#include <stdio.h>
#include <stdbool.h>

#include "src/ece315_button.h"
#include "src/ece315_buzzer.h"
#include "src/ece315_leds.h"

#define UART_ID    uart0
#define BAUD_RATE  115200

#define UART_TX_PIN 0
#define UART_RX_PIN 1

// 一共 12 个灯位，对应 LEDs[1] ~ LEDs[12]
#define NUM_LED_SLOTS     12
#define INITIAL_DELAY_MS  50   // 初始速度：50ms 移动一次
#define DELAY_STEP_MS      5   // 每次成功减 5ms
#define MIN_DELAY_MS      10   // 最小间隔

// 这个数组在 ece315_leds.c 里定义，这里声明一下
extern led_packet_t LEDs[14];

// ===================== LED 颜色配置 =====================

// 每个位置的物理颜色（根据讲义上的图片来填）
typedef enum {
    SLOT_RED,
    SLOT_YELLOW,
    SLOT_GREEN
} slot_color_t;

/*
 * 重要：下面这个数组 **必须** 按照老师给的图片，从某个参考位置开始，
 * 顺时针一个个填对颜色：SLOT_RED / SLOT_YELLOW / SLOT_GREEN。
 *
 * 这里是示例填法，你要根据你自己的 LED 环形图修改！
 */
static const slot_color_t slot_colors[NUM_LED_SLOTS] = {
    SLOT_GREEN,  // 0 
    SLOT_GREEN,    // 1
    SLOT_YELLOW, // 2
    SLOT_YELLOW,  // 3
    SLOT_YELLOW,    // 4
    SLOT_RED, // 5
    SLOT_RED,  // 6
    SLOT_RED,    // 7
    SLOT_YELLOW, // 8
    SLOT_YELLOW,    // 9
    SLOT_YELLOW, // 10
    SLOT_GREEN     // 11
};

// 判断某个位置是不是“绿色位置”（得分位置）
static inline bool slot_is_green(uint8_t slot)
{
    return slot_colors[slot] == SLOT_GREEN;
}

// ===================== LED 控制函数 =====================

// 根据 slot_colors 和 active_slot，只点亮当前 Active LED，其余关掉
static void set_active_led(uint8_t active_slot)
{
    // LEDs[0] 是 Start Frame，LEDs[13] 是 End Frame，不碰
    // 先关掉 12 个 LED
    for (int i = 1; i <= 12; i++) {
        LEDs[i].command = 0x9f;
        LEDs[i].red     = 0x00;
        LEDs[i].green   = 0x00;
        LEDs[i].blue    = 0x00;
    }

    // 打开当前 active_slot 对应的那个灯
    led_packet_t *p = &LEDs[active_slot + 1];

    p->command = 0x9f;
    switch (slot_colors[active_slot]) {
        case SLOT_RED:
            p->red   = 0x3f;
            p->green = 0x00;
            p->blue  = 0x00;
            break;
        case SLOT_GREEN:
            p->red   = 0x00;
            p->green = 0x3f;
            p->blue  = 0x00;
            break;
        case SLOT_YELLOW:
            p->red   = 0x3f;
            p->green = 0x3f;
            p->blue  = 0x00;
            break;
    }
}

// 把 LEDs[] 通过 SPI 发送出去
static void send_leds(void)
{
    for (int i = 0; i < 14; i++) {
        spi_write_blocking(SPI_PORT, (uint8_t *)&LEDs[i], 4);
    }
}

// 所有 12 个 LED 亮（这里用白色，你也可以改成红色等）
static void set_all_leds_on(void)
{
    for (int i = 1; i <= 12; i++) {
        LEDs[i].command = 0x9f;
        LEDs[i].red     = 0x3f;
        LEDs[i].green   = 0x3f;
        LEDs[i].blue    = 0x3f;
    }
    send_leds();
}

// 所有 12 个 LED 灭
static void set_all_leds_off(void)
{
    for (int i = 1; i <= 12; i++) {
        LEDs[i].command = 0x9f;
        LEDs[i].red     = 0x00;
        LEDs[i].green   = 0x00;
        LEDs[i].blue    = 0x00;
    }
    send_leds();
}

// ===================== Game Over 闪烁 + 重启 =====================

// Game Over 后：
// 1. 所有 LED 以 1Hz 频率闪烁（亮 0.5s / 灭 0.5s）
// 2. 在闪烁过程中随时检查按键，“刚刚按下”则返回，重新开始游戏
static void wait_for_restart_with_flashing(void)
{
    bool prev = ece315_button_pressed();

    while (1) {
        // ---- 全亮 500ms ----
        set_all_leds_on();
        for (int i = 0; i < 50; i++) {  // 50 * 10ms = 500ms
            sleep_ms(10);
            bool curr  = ece315_button_pressed();
            bool edge  = (!prev && curr);  // 未按 -> 按下 的边沿
            prev       = curr;
            if (edge) {
                return; // 按键重启
            }
        }

        // ---- 全灭 500ms ----
        set_all_leds_off();
        for (int i = 0; i < 50; i++) {
            sleep_ms(10);
            bool curr  = ece315_button_pressed();
            bool edge  = (!prev && curr);
            prev       = curr;
            if (edge) {
                return; // 按键重启
            }
        }
    }
}

// ============================= main =============================

int main(void)
{
    stdio_init_all();

    // UART 用于 printf 调试（可选）
    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_TX_PIN, UART_FUNCSEL_NUM(UART_ID, UART_TX_PIN));
    gpio_set_function(UART_RX_PIN, UART_FUNCSEL_NUM(UART_ID, UART_RX_PIN));

    // 初始化 SPI、按键、蜂鸣器
    ece315_spi_init();
    ece315_button_init();
    // 2.5kHz, 50% duty，满足题目要求
    ece315_buzzer_init(BUZZER_PIN, 2500, 50);

    // 整个程序一直循环玩新的一局
    while (1) {
        // ========= 1. 初始化一局 =========
        uint8_t active_slot   = 0;                   // 当前 Active LED 在 0~11
        int     led_delay_ms  = INITIAL_DELAY_MS;    // 初始速度 50ms
        bool    game_over     = false;
        bool    prev_button   = false;               // 本局内的按键前一状态

        // 上电/开局时点亮第一个 Active LED
        set_active_led(active_slot);
        send_leds();

        // ========= 2. 本局游戏循环 =========
        while (!game_over) {
            // 让当前 Active LED 停留一段时间
            sleep_ms(led_delay_ms);

            // 检测按键是否“刚刚按下”
            bool curr_button  = ece315_button_pressed();
            bool just_pressed = (!prev_button && curr_button);
            prev_button       = curr_button;

            if (just_pressed) {
                printf("Button pressed at slot %d\n", active_slot);

                if (slot_is_green(active_slot)) {
                    // ===== 成功：按在绿色位置 =====
                    ece315_buzzer_on();
                    sleep_ms(250);      // 蜂鸣器响 250ms
                    ece315_buzzer_off();

                    sleep_ms(1000);     // 再停 1 秒（LED 暂停）

                    // 之后游戏继续，移动间隔减小 5ms
                    if (led_delay_ms > MIN_DELAY_MS + DELAY_STEP_MS) {
                        led_delay_ms -= DELAY_STEP_MS;
                    } else {
                        led_delay_ms = MIN_DELAY_MS;
                    }
                } else {
                    // ===== 失败：按在非绿色位置，游戏结束 =====
                    printf("Game Over! Wrong slot: %d\n", active_slot);
                    game_over = true;
                    break;
                }
            }

            // 顺时针移动 Active LED（右转/clockwise）
            active_slot = (active_slot + 1) % NUM_LED_SLOTS;
            set_active_led(active_slot);
            send_leds();
        }

        // ========= 3. Game Over：所有灯 1Hz 闪烁，按键重启 =========
        printf("Game Over! Press button to restart...\n");
        wait_for_restart_with_flashing();

        // 回到 while(1) 顶部，重新开始新的一局
    }

    return 0;  // 实际上永远走不到
}