#include "motor_demo/motor_demo.h"

static size_t motor_demo_next(const motor_demo_t *rb, size_t index)
{
    size_t next = index + 1U;
    return (next == rb->capacity) ? 0U : next;
}

motor_demo_status_t motor_demo_init(motor_demo_t *rb, uint8_t *storage, size_t capacity)
{
    if ((rb == NULL) || (storage == NULL)) {
        return MOTOR_DEMO_ERR_NULL;
    }
    if (capacity == 0U) {
        return MOTOR_DEMO_ERR_SIZE;
    }
    rb->storage = storage;
    rb->capacity = capacity;
    motor_demo_reset(rb);
    return MOTOR_DEMO_OK;
}

motor_demo_status_t motor_demo_push(motor_demo_t *rb, uint8_t value)
{
    if (rb == NULL) {
        return MOTOR_DEMO_ERR_NULL;
    }
    if (rb->count == rb->capacity) {
        return MOTOR_DEMO_ERR_FULL;
    }
    rb->storage[rb->head] = value;
    rb->head = motor_demo_next(rb, rb->head);
    rb->count++;
    return MOTOR_DEMO_OK;
}

motor_demo_status_t motor_demo_pop(motor_demo_t *rb, uint8_t *out)
{
    motor_demo_status_t status = motor_demo_peek(rb, out);
    if (status == MOTOR_DEMO_OK) {
        rb->tail = motor_demo_next(rb, rb->tail);
        rb->count--;
    }
    return status;
}

motor_demo_status_t motor_demo_peek(const motor_demo_t *rb, uint8_t *out)
{
    if ((rb == NULL) || (out == NULL)) {
        return MOTOR_DEMO_ERR_NULL;
    }
    if (rb->count == 0U) {
        return MOTOR_DEMO_ERR_EMPTY;
    }
    *out = rb->storage[rb->tail];
    return MOTOR_DEMO_OK;
}

void motor_demo_reset(motor_demo_t *rb)
{
    if (rb != NULL) {
        rb->head = 0U;
        rb->tail = 0U;
        rb->count = 0U;
    }
}

size_t motor_demo_count(const motor_demo_t *rb)
{
    return (rb == NULL) ? 0U : rb->count;
}

bool motor_demo_is_empty(const motor_demo_t *rb)
{
    return motor_demo_count(rb) == 0U;
}

bool motor_demo_is_full(const motor_demo_t *rb)
{
    return (rb != NULL) && (rb->count == rb->capacity);
}
