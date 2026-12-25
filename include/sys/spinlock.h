#ifndef MCK_SYS_SPINLOCK_H
#define MCK_SYS_SPINLOCK_H

#include "core.h"

typedef struct mck_spinlock {
    volatile unsigned long locked;
} mck_spinlock;

/* Initializes a spinlock in the unlocked state. */
void mck_spinlock_init(mck_spinlock *lock);

/* Attempts to acquire the spinlock without blocking; returns 1 on success, 0 if held. */
int  mck_spinlock_try_lock(mck_spinlock *lock);

/* Spins until the spinlock is acquired. */
void mck_spinlock_lock(mck_spinlock *lock);

/* Releases a previously acquired spinlock. */
void mck_spinlock_unlock(mck_spinlock *lock);

#endif
