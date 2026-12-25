/*
 *  Copyright (c) 2015, United States government as represented by the
 *  administrator of the National Aeronautics Space Administration.
 *  All rights reserved. This software was created at NASA Glenn
 *  Research Center pursuant to government contracts.
 */

/**
 * \file
 *
 * I/O adapter for discrete (digitial gpio) interfaces
 */

#ifndef PSP_IODRIVER_DISCRETE_IO_H
#define PSP_IODRIVER_DISCRETE_IO_H

/**
 * Type abstraction for expressing digital logic levels.
 *
 * This value will be filled starting with the LSB. A typical GPIO logic channel is 1 bit, so
 * only the LSB is signficiant and the other bits are not used.
 *
 * This allows single channels up to 8 bits wide, but multiple "channels" could be concatenated
 * using a multi-read/write opcode to allow atomic access to any number of bits.
 */
typedef uint8 PSP_IODriver_GpioLevel_t;

/**
 * Enumerated names for typical digital 1-bit logic channel states.
 *
 * For convenience / code readability.
 */
enum
{
    PSP_IODriver_GPIO_LOGIC_LOW  = 0,
    PSP_IODriver_GPIO_LOGIC_HIGH = 1
};

/**
 * Complete API container for gpio read/write commands.
 * This allows reading/writing multiple channels at once with a single entry into the API.
 * As each entry into the API needs to acquire a mutex for serialization, this can be much
 * more efficient to read channels through this means rather than single channel read/write.
 */
typedef struct
{
    uint16 NumChannels;                    /**<  Number of channels in the i/o structure (length of "samples" array) */
    PSP_IODriver_GpioLevel_t *Samples; /**<  Array for digital logic levels */
} PSP_IODriver_GpioRdWr_t;

/**
 * Opcodes specific to digital GPIO devices
 */
enum
{
    PSP_IODriver_DISCRETE_IO_NOOP = PSP_IODriver_DISCRETE_IO_CLASS_BASE,

    PSP_IODriver_DISCRETE_IO_READ_CHANNELS,  /**< PSP_IODriver_GpioRdWr_t argument */
    PSP_IODriver_DISCRETE_IO_WRITE_CHANNELS, /**< PSP_IODriver_GpioRdWr_t argument */

    PSP_IODriver_DISCRETE_IO_MAX
};

#endif /* PSP_IODRIVER_DISCRETE_IO_H */
