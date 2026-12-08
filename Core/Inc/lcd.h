#ifndef LCD_H
#define LCD_H
#include <stdint.h>
extern volatile uint8_t lcd_ready;
extern volatile uint32_t lcd_errors,lcd_frames;
void lcd_init(void);
void lcd_set_lines(const char *line1,const char *line2);
void lcd_run(void);
#endif
