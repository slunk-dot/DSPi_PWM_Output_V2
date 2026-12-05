#include "dspi_log.h"
#include "hardware/dma.h"
#include "hardware/uart.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define LOG_UART_ID uart0
#define LOG_BAUD_RATE 2000000
#define LOG_UART_TX_PIN 0
#define LOG_UART_RX_PIN 1
#define LOG_DMA_CHANNEL 15

#define DSPI_LOG_BUF_SIZE 256

static bool is_setup = false;
static char buf_a[DSPI_LOG_BUF_SIZE] = {};
static char buf_b[DSPI_LOG_BUF_SIZE] = {};
static uint32_t cur_buf = 0;
static uint32_t cur_buf_pos = 0;

static recursive_mutex_t mutex;
uint32_t dspi_log_enabled = 0;
uint32_t dspi_log_truncate = 0;
uint32_t dspi_log_autoflush = 1;
static uint64_t last_flush_time = 0;
static uint32_t last_flush_size = 0;

static inline void setup() {
    if (is_setup) {
        return;
    }
    recursive_mutex_init(&mutex);
    if (!recursive_mutex_try_enter(&mutex, NULL)) {
        sleep_ms(1);
        return;
    }
    uart_init(LOG_UART_ID, LOG_BAUD_RATE);
    uart_set_fifo_enabled(LOG_UART_ID, true);
    gpio_set_function(LOG_UART_TX_PIN, UART_FUNCSEL_NUM(LOG_UART_ID, LOG_UART_TX_PIN));
#ifdef LOG_UART_RX_PIN
    gpio_set_function(LOG_UART_RX_PIN, UART_FUNCSEL_NUM(LOG_UART_ID, LOG_UART_RX_PIN));
#endif
    if (dma_channel_is_claimed(LOG_DMA_CHANNEL)) {
        recursive_mutex_exit(&mutex);
        printf("dma is clained\n");
        return;
    }
    dma_channel_claim(LOG_DMA_CHANNEL);
    dma_channel_config_t c = dma_channel_get_default_config(LOG_DMA_CHANNEL);
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);
    channel_config_set_transfer_data_size(&c, DMA_SIZE_8);
    channel_config_set_dreq(&c, uart_get_dreq(LOG_UART_ID, true));
    dma_channel_configure(LOG_DMA_CHANNEL, &c, &uart_get_hw(LOG_UART_ID)->dr, NULL, 0, false);

    is_setup = true;
    recursive_mutex_exit(&mutex);
}

// vfctprintf
static inline void dspi_log_do_autoflush() {
    if (dspi_log_autoflush) {
        uint64_t tx_time = last_flush_size * 10 * LOG_BAUD_RATE / 1000000;
        tx_time += 10;
        if (last_flush_time + tx_time < time_us_64()) {
            dspi_log_flush();
        }
    }
}

void _dspi_log(const char *format, va_list ap) {
    setup();
    if (!recursive_mutex_enter_timeout_us(&mutex, 100)) {
        return;
    }
    char *write;
    if (cur_buf & 0x01) {
        write = &buf_b[cur_buf_pos];
    } else {
        write = &buf_a[cur_buf_pos];
    }
    int32_t free = DSPI_LOG_BUF_SIZE - cur_buf_pos;
    if (free < 3) {
        recursive_mutex_exit(&mutex);
        return;
    }
    int ret = vsnprintf(write, free - 1, format, ap);
    if (ret > 0) {
        if (ret > free - 1) {
            // truncated, buffer is full
            cur_buf_pos = DSPI_LOG_BUF_SIZE;
            write[DSPI_LOG_BUF_SIZE - 1] = '\0';
        } else {
            cur_buf_pos += ret;
        }
    }
    dspi_log_do_autoflush();
    recursive_mutex_exit(&mutex);
}

void dspi_log(char *format, ...) {
    if (!dspi_log_enabled) {
        return;
    }
    va_list ap;
    va_start(ap, format);
    _dspi_log(format, ap);
    va_end(ap);
}

void dspi_log_now(char *format, ...) {
    if (!dspi_log_enabled) {
        return;
    }
    va_list ap;
    va_start(ap, format);
    _dspi_log(format, ap);
    va_end(ap);
    dspi_log_flush();
}

void dspi_log_puts(const char *str) {
    if (!dspi_log_enabled) {
        return;
    }
    setup();
    if (!recursive_mutex_enter_timeout_us(&mutex, 100)) {
        return;
    }
    char *write;
    if (cur_buf & 0x01) {
        write = &buf_b[cur_buf_pos];
    } else {
        write = &buf_a[cur_buf_pos];
    }
    int i;
    while (cur_buf_pos < DSPI_LOG_BUF_SIZE - 2 && str[i]) {
        write[i] = str[i];
        i++;
        cur_buf_pos++;
    }
    write[cur_buf_pos] = '\0';
    recursive_mutex_exit(&mutex);
}

void dspi_log_puts_now(const char *str) {
    if (!dspi_log_enabled) {
        return;
    }
    dspi_log_puts(str);
    dspi_log_flush();
}

void dspi_log_flush() {
    if (!dspi_log_enabled) {
        return;
    }
    if (!cur_buf_pos) {
        return;
    }
    char *read;
    setup();
    dma_channel_wait_for_finish_blocking(LOG_DMA_CHANNEL);
    if (!recursive_mutex_enter_timeout_us(&mutex, 100)) {
        return;
    }
    if (cur_buf & 0x01) {
        read = buf_b;
    } else {
        read = buf_a;
    }
    // read[DSPI_LOG_BUF_SIZE-1] = '\0';
    last_flush_time = time_us_64();
    last_flush_size = cur_buf_pos;
    dma_channel_transfer_from_buffer_now(LOG_DMA_CHANNEL, read, dma_encode_transfer_count(cur_buf_pos));
    cur_buf++;
    cur_buf_pos = 0;
    recursive_mutex_exit(&mutex);
    // dma_channel_wait_for_finish_blocking(LOG_DMA_CHANNEL);
}

void hexdump_16x2(uint32_t *buf, int len) {
    if (!dspi_log_enabled) {
        return;
    }
    setup();
    if (!recursive_mutex_enter_timeout_us(&mutex, 100)) {
        return;
    }
    dspi_log("%p:\n", buf);
    for (int i = 0; i < len; i += 16) {
        dspi_log("%04x: ", i);
        for (int j = 0; j < 16 && i + j < len; j++) {
            uint32_t left = (buf[i + j] & 0xffff0000) >> 16;
            uint32_t right = buf[i + j] & 0xffff;
            dspi_log("%04x %04x   ", left, right);
        }
        dspi_log("\n");
    }
    recursive_mutex_exit(&mutex);
}

void float_dump(float *buf, int len) {
    if (!dspi_log_enabled) {
        return;
    }
    setup();
    if (!recursive_mutex_enter_timeout_us(&mutex, 100)) {
        return;
    }
    dspi_log("%p:\n", buf);
    for (int i = 0; i < len; i += 16) {
        dspi_log("%02x: ", i);
        for (int j = 0; j < 16 && i + j < len; j += 2) {
            float left = buf[i + j];
            float right = buf[i + j + 1];
            dspi_log("%1.2f %1.2f   ", left, right);
        }
        dspi_log("\n");
    }
    recursive_mutex_exit(&mutex);
}
