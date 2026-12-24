#ifndef PGMSPACE_COMPAT_H
#define PGMSPACE_COMPAT_H

// AVR needs <avr/pgmspace.h> for PROGMEM and pgm_read_byte().
// ESP32 (and other non-AVR Arduino cores) provide them in <pgmspace.h>.
#if defined(__AVR__)
#include <avr/pgmspace.h>
#else
#include <pgmspace.h>
#endif

#endif
