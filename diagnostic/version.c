/* ATmega8515 Funcard diagnostic. T=0 byte transport: src/SOSSE/io.s. */
#include <avr/io.h>
#include <stdint.h>

extern uint8_t recbytet0(void);
extern void sendbytet0(uint8_t);

int main(void) {
    static const char version[] = "LEIA-DIAG-01";
    ACSR = _BV(ACD);
    PORTB |= _BV(PB6);
    sendbytet0(0x3b);
    sendbytet0(0x00); /* Direct convention, default T=0, no historical bytes. */
    for (;;) {
        uint8_t cla = recbytet0(), ins = recbytet0(), p1 = recbytet0(), p2 = recbytet0(), le = recbytet0();
        uint16_t status = 0x9000;
        if (cla != 0x80) status = 0x6e00;
        else if (ins != 0xca) status = 0x6d00;
        else if (p1 || p2) status = 0x6a86;
        else if (le != sizeof(version)-1) status = 0x6c00 | (sizeof(version)-1);
        else {
            sendbytet0(ins);
            for (uint8_t i = 0; i < sizeof(version)-1; i++) sendbytet0(version[i]);
        }
        sendbytet0(status >> 8);
        sendbytet0((uint8_t)status);
    }
}
