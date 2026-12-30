#include "rent.h"

void Rent_ComputePrice(int dailyRate, int days, int qty,
                       double *base, double *finalPrice,
                       const wchar_t **note) {
    if (dailyRate < 0) dailyRate = 0;
    if (days < 1) days = 1;
    if (qty < 1) qty = 1;

    double raw = (double)dailyRate * (double)days * (double)qty;
    double total = raw;
    const wchar_t *reason = L"原價（未達折扣條件）";

    if (qty == 1 && days >= 7) {
        total = raw * 0.95;
        reason = L"單車租滿 7 天，享 95 折";
    } else if (qty >= 2) {
        total = raw * 0.95;
        reason = L"多車租借，享 95 折";
    }

    if (base) *base = raw;
    if (finalPrice) *finalPrice = total;
    if (note) *note = reason;
}

void Rent_TrimTrailing(wchar_t *s) {
    if (!s) return;
    size_t len = wcslen(s);
    while (len > 0 && (s[len - 1] == L'\r' || s[len - 1] == L'\n' ||
                       s[len - 1] == L' '  || s[len - 1] == L'\t')) {
        s[len - 1] = L'\0';
        len--;
    }
}

void Rent_SanitizeSingleLine(wchar_t *s) {
    if (!s) return;
    for (size_t i = 0; s[i] != L'\0'; i++) {
        if (s[i] == L'\r' || s[i] == L'\n') {
            s[i] = L' ';
        }
    }
    Rent_TrimTrailing(s);
}
