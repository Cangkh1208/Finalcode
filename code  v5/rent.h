#ifndef RENT_H
#define RENT_H

#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

void Rent_ComputePrice(int dailyRate, int days, int qty,
                       double *base, double *finalPrice,
                       const wchar_t **note);

void Rent_TrimTrailing(wchar_t *s);
void Rent_SanitizeSingleLine(wchar_t *s);

#ifdef __cplusplus
}
#endif

#endif
