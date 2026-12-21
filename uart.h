#ifndef UART_H
#define	UART_H


#define RX_PIN					TRISC7
#define TX_PIN					TRISC6

void init_uart(void);
void uart_putch(unsigned char byte);
int uart_puts(const char *s);
unsigned char uart_getch(void);
unsigned char getch_with_timeout(unsigned short max_time);
unsigned char uart_getche(void);


#endif	/* UART_H */

