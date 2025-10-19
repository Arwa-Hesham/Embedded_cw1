#ifndef MACROS_TYPES_H_
#define MACROS_TYPES_H_

/* Bit macros */
#define SetBit(REG, BIT)     ((REG) |= (1 << (BIT)))
#define ClearBit(REG, BIT)   ((REG) &= (~(1 << (BIT))))
#define BitIsSet(REG, BIT)   ((REG) & (1 << (BIT)))

/* Common constants */
#ifndef NULL
#define NULL                 ((void*)0)
#endif

#define OutputPort           0xFF
#define InputPort            0x00

/* Type definitions */
typedef unsigned char        uint8;
typedef signed char          sint8;
typedef unsigned short       uint16;
typedef signed short         sint16;
typedef unsigned long        uint32;
typedef signed long          sint32;

#endif /* MACROS_TYPES_H_ */


