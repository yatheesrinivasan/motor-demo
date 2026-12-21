/**
 * @file motor_demo.h
 * @brief Fixed-capacity byte ring buffer (FIFO) with caller-provided storage.
 *
 * Sample component of the Golden Path template. Embedded-friendly by design:
 * no dynamic memory, no global state, explicit status codes, C11.
 * Replace it with your own component; keep the structure.
 */
#ifndef MOTOR_DEMO_H
#define MOTOR_DEMO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MOTOR_DEMO_OK = 0,
    MOTOR_DEMO_ERR_NULL,  /**< a required pointer argument was NULL */
    MOTOR_DEMO_ERR_SIZE,  /**< capacity of zero */
    MOTOR_DEMO_ERR_FULL,  /**< push on a full buffer; data unchanged */
    MOTOR_DEMO_ERR_EMPTY  /**< pop/peek on an empty buffer */
} motor_demo_status_t;

typedef struct {
    uint8_t *storage;
    size_t capacity;
    size_t head;  /**< index of the next write */
    size_t tail;  /**< index of the next read */
    size_t count; /**< number of stored bytes */
} motor_demo_t;

/** Initialise @p rb over @p storage of @p capacity bytes. */
motor_demo_status_t motor_demo_init(motor_demo_t *rb, uint8_t *storage, size_t capacity);

/** Append one byte. Returns MOTOR_DEMO_ERR_FULL (no overwrite) when full. */
motor_demo_status_t motor_demo_push(motor_demo_t *rb, uint8_t value);

/** Remove the oldest byte into @p out. */
motor_demo_status_t motor_demo_pop(motor_demo_t *rb, uint8_t *out);

/** Read the oldest byte into @p out without removing it. */
motor_demo_status_t motor_demo_peek(const motor_demo_t *rb, uint8_t *out);

/** Discard all content. */
void motor_demo_reset(motor_demo_t *rb);

size_t motor_demo_count(const motor_demo_t *rb);
bool motor_demo_is_empty(const motor_demo_t *rb);
bool motor_demo_is_full(const motor_demo_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_DEMO_H */
