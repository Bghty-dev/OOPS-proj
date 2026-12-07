#ifndef UTIL_H
#define UTIL_H

template <class T>
T clampTo(T value, T low, T high) {
    if (value < low) return low ;
    if (value > high) return high ;
    return value ;
}

#endif
