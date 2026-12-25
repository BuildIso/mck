#include "sys/spinlock.h"

void mck_spinlock_init(mck_spinlock *lock) {
    if (!lock) return;
    lock->locked = 0;
}

int mck_spinlock_try_lock(mck_spinlock *lock) {
    if (!lock) return 0;
    if (lock->locked) return 0;
    lock->locked = 1;
    return 1;
}

void mck_spinlock_lock(mck_spinlock *lock) {
    if (!lock) return;
    while (!mck_spinlock_try_lock(lock)) {
    }
}

void mck_spinlock_unlock(mck_spinlock *lock) {
    if (!lock) return;
    lock->locked = 0;
}
