#ifndef _DSPI_LOG_H
#define _DSPI_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t dspi_log_enabled;
extern uint32_t dspi_log_truncate;

inline void dspi_log_enable() {
    dspi_log_enabled = 1;
}

inline void dspi_log_disable() {
    dspi_log_enabled = 0;
}

inline void dspi_log_set_truncate() {
    dspi_log_truncate = 1;
}

inline void dspi_log_set_block() {
    dspi_log_truncate = 0;
}

void dspi_log(char *format, ...);
void dspi_log_now(char *format, ...);
void dspi_log_puts(const char *str);
void dspi_log_puts_now(const char *str);
void dspi_log_flush();
void hexdump_16x2(uint32_t *buf, int len);
void float_dump(float *buf, int len);

#ifdef __cplusplus
extern
}
#endif

#endif
