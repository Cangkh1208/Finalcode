#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_CAR_COUNT 25
#define MAX_CARS 100
#define MAX_USERS 100
#define CAR_FILE "added_cars.txt"
#define USER_FILE "users.txt"
#define ORDER_FILE "orders.txt"
#define DEFAULT_CUSTOM_INTRO L"管理員自訂新增車款，詳細配備與車況請洽門市現場確認。"

/* 登入視窗控制項 ID */
#define ID_LOGIN_USER 301
#define ID_LOGIN_PASS 302
#define ID_LOGIN_BTN  303
#define ID_REG_BTN    304
#define ID_LOGIN_EXIT 305

/* 主視窗控制項 ID */
#define ID_BTN_LIST       101
#define ID_BTN_CALC       102
#define ID_BTN_ADD        103
#define ID_BTN_CLEAR      104
#define ID_BTN_LOGOUT     105
#define ID_BTN_EXIT       106
#define ID_BTN_ORDER      107
#define ID_BTN_ORDERS     108
#define ID_BTN_ALL_ORDERS 109

#define ID_LIST_CARS  201
#define ID_BTN_DAY_M  202
#define ID_BTN_DAY_P  203
#define ID_BTN_CNT_M  204
#define ID_BTN_CNT_P  205
#define ID_STATIC_DAY 206
#define ID_STATIC_CNT 207
#define ID_EDIT_NAME  208
#define ID_EDIT_RATE  209
#define ID_BTN_SAVE   210
#define ID_EDIT_OUT   211
#define ID_EDIT_INTRO 212
#define ID_BTN_UPDATE 213
#define ID_BTN_DELETE 214

typedef struct {
    wchar_t name[64];
    int dailyRate;
    wchar_t intro[160];
} Car;

typedef struct {
    wchar_t username[32];
    wchar_t password[32];
} User;

static Car g_cars[MAX_CARS] = {
    { L"Toyota Vios", 1200, L"1.5L 四門小型房車，車身輕巧省油、保養平實，適合市區通勤與短途代步。" },
    { L"Toyota Yaris", 1250, L"五門小型掀背車，迴轉半徑小、停車方便，後座放倒可擴充行李空間。" },
    { L"Toyota Corolla Altis", 1500, L"台灣常見中型四門房車，乘坐空間均衡、行路平穩，長途高速巡航省心。" },
    { L"Toyota Corolla Cross", 1800, L"跨界小型休旅，上下車高度適中、後廂實用，兼顧市區靈活與家庭出遊。" },
    { L"Toyota RAV4", 2200, L"中型休旅車，車室與行李廂空間寬敞，長途載人載物與郊區旅遊都充裕。" },
    { L"Toyota Camry", 2400, L"中大型四門房車，軸距長、後座腿部空間寬裕，隔音與長途舒適性佳。" },
    { L"Toyota Sienta", 1900, L"緊湊型廂式 MPV，採低地板與側滑門設計，上下車輕鬆且座椅機能彈性。" },
    { L"Honda Fit", 1300, L"五門小型掀背車，A 柱視野開闊，搭配彈性後座收折設計，載物變化多。" },
    { L"Honda Civic", 1750, L"運動化中型房車／掀背車系，低重心底盤與轉向反應明快，開起來俐落。" },
    { L"Honda HR-V", 1850, L"都會跨界休旅，車室空間利用率高，後座支援上掀與傾倒收納。" },
    { L"Honda CR-V", 2300, L"家庭取向中型休旅，後座寬敞且行李廂平整，適合多人長途旅行。" },
    { L"Nissan Tiida", 1250, L"主打大空間的緊湊型五門掀背車，後座膝部空間充裕、座椅柔軟舒適。" },
    { L"Nissan Sentra", 1550, L"中型四門房車，外型修長流線，座椅支撐柔和，偏向舒適代步設定。" },
    { L"Nissan Kicks", 1700, L"小型都會跨界休旅，車長適中好鑽巷弄，高坐姿讓市區視野更清楚。" },
    { L"Nissan X-Trail", 2250, L"中型休旅車，車艙隔音與座椅舒適度突出，適合全家跨縣市出遊。" },
    { L"Mazda 2", 1300, L"日系小型五門掀背車，車身緊湊好操控，內裝質感在同級小車中細膩。" },
    { L"Mazda 3", 1650, L"中型房車／掀背車，主打人馬一體轉向手感與簡潔精緻的座艙鋪陳。" },
    { L"Mazda CX-30", 1900, L"尺碼介於 CX-3 與 CX-5 之間的跨界休旅，兼顧都會停車便利與座艙質感。" },
    { L"Mazda CX-5", 2300, L"中型休旅車，底盤紮實安靜、內裝用料講究，適合重視行車質感的旅客。" },
    { L"Ford Focus", 1600, L"歐系調校中型掀背／房車，高速穩定性與彎道支撐性鮮明，駕駛感紮實。" },
    { L"Ford Kuga", 2150, L"歐系底盤設定中型休旅，動力充沛、高速巡航穩健，空間足以應付家庭出遊。" },
    { L"Hyundai Venue", 1650, L"入門小型都會休旅，外型方正俐落、車身短小好停車，適合雙人輕旅行。" },
    { L"Hyundai Tucson L", 2200, L"長軸設定中型休旅，後座腿部空間與行李容積寬敞，長途乘坐輕鬆。" },
    { L"Mitsubishi Colt Plus", 1150, L"經濟型高頂小車，車身窄好停車，後廂底板可下潛調整以增加載物高度。" },
    { L"Suzuki Swift", 1350, L"輕量化五門小型掀背車，軸距短、轉向靈活，山路與市區穿梭都很輕快。" }
};

static User g_users[MAX_USERS] = {
    { L"admin", L"1234" },
    { L"user", L"0000" }
};

static int g_carCount = DEFAULT_CAR_COUNT;
static int g_carsLoaded = 0;
static int g_userCount = 2;
static int g_days = 1;
static int g_qty = 1;
static int g_loginPassed = 0;
static int g_wantLogout = 0;
static wchar_t g_currentUser[32] = L"";

static HWND g_hLoginUser, g_hLoginPass;
static HWND g_hList, g_hDayText, g_hCntText, g_hEditName, g_hEditRate, g_hEditIntro, g_hOut;
static HFONT g_hFont;

static int IsAdminAccount(void) {
    return wcscmp(g_currentUser, L"admin") == 0;
}

static void SetFontAll(HWND hCtrl) {
    SendMessageW(hCtrl, WM_SETFONT, (WPARAM)g_hFont, TRUE);
}

static void TrimTrailing(wchar_t *s) {
    size_t len = wcslen(s);
    while (len > 0 && (s[len - 1] == L'\r' || s[len - 1] == L'\n' || s[len - 1] == L' ' || s[len - 1] == L'\t')) {
        s[len - 1] = L'\0';
        len--;
    }
}

static void SanitizeSingleLine(wchar_t *s) {
    for (size_t i = 0; s[i] != L'\0'; i++) {
        if (s[i] == L'\r' || s[i] == L'\n') {
            s[i] = L' ';
        }
    }
    TrimTrailing(s);
}

static void LoadUsers(void) {
    FILE *fp = fopen(USER_FILE, "r");
    char line[160];
    if (!fp) return;
    while (fgets(line, sizeof(line), fp) && g_userCount < MAX_USERS) {
        char *sep = strchr(line, ',');
        wchar_t u[32] = { 0 }, p[32] = { 0 };
        int exists = 0;
        if (!sep) continue;
        *sep = '\0';
        MultiByteToWideChar(CP_UTF8, 0, line, -1, u, 32);
        MultiByteToWideChar(CP_UTF8, 0, sep + 1, -1, p, 32);
        TrimTrailing(u);
        TrimTrailing(p);
        if (wcslen(u) == 0 || wcslen(p) == 0) continue;
        for (int i = 0; i < g_userCount; i++) {
            if (wcscmp(g_users[i].username, u) == 0) {
                exists = 1;
                break;
            }
        }
        if (!exists) {
            wcscpy(g_users[g_userCount].username, u);
            wcscpy(g_users[g_userCount].password, p);
            g_userCount++;
        }
    }
    fclose(fp);
}

static void AppendUser(const wchar_t *u, const wchar_t *p) {
    FILE *fp = fopen(USER_FILE, "a");
    char u8[128], p8[128];
    if (!fp) return;
    WideCharToMultiByte(CP_UTF8, 0, u, -1, u8, sizeof(u8), NULL, NULL);
    WideCharToMultiByte(CP_UTF8, 0, p, -1, p8, sizeof(p8), NULL, NULL);
    fprintf(fp, "%s,%s\n", u8, p8);
    fclose(fp);
}

static void LoadAddedCars(void) {
    if (g_carsLoaded) return;
    g_carsLoaded = 1;
    FILE *fp = fopen(CAR_FILE, "r");
    char line[768];
    if (!fp) return;
    while (fgets(line, sizeof(line), fp) && g_carCount < MAX_CARS) {
        char *sep1 = strchr(line, ',');
        if (!sep1) continue;
        *sep1 = '\0';

        char *ratePart = sep1 + 1;
        char *sep2 = strchr(ratePart, ',');
        if (sep2) {
            *sep2 = '\0';
        }

        int rate = atoi(ratePart);
        if (rate <= 0) continue;

        MultiByteToWideChar(CP_UTF8, 0, line, -1, g_cars[g_carCount].name, 64);
        TrimTrailing(g_cars[g_carCount].name);
        g_cars[g_carCount].dailyRate = rate;

        if (sep2) {
            wchar_t customIntro[160] = { 0 };
            MultiByteToWideChar(CP_UTF8, 0, sep2 + 1, -1, customIntro, 160);
            SanitizeSingleLine(customIntro);
            if (wcslen(customIntro) > 0) {
                wcscpy(g_cars[g_carCount].intro, customIntro);
            } else {
                wcscpy(g_cars[g_carCount].intro, DEFAULT_CUSTOM_INTRO);
            }
        } else {
            wcscpy(g_cars[g_carCount].intro, DEFAULT_CUSTOM_INTRO);
        }
        g_carCount++;
    }
    fclose(fp);
}

static void RewriteAddedCarsFile(void) {
    FILE *fp = fopen(CAR_FILE, "w");
    if (!fp) return;
    for (int i = DEFAULT_CAR_COUNT; i < g_carCount; i++) {
        char name8[192], intro8[512];
        WideCharToMultiByte(CP_UTF8, 0, g_cars[i].name, -1, name8, sizeof(name8), NULL, NULL);
        WideCharToMultiByte(CP_UTF8, 0, g_cars[i].intro, -1, intro8, sizeof(intro8), NULL, NULL);
        fprintf(fp, "%s,%d,%s\n", name8, g_cars[i].dailyRate, intro8);
    }
    fclose(fp);
}

static void RefreshCarList(int selectIdx) {
    wchar_t buf[128];
    SendMessageW(g_hList, LB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_carCount; i++) {
        const wchar_t *tag = (i >= DEFAULT_CAR_COUNT) ? L"[自訂] " : L"";
        swprintf(buf, 128, L"%2d. %s%s  (NT$ %d / 天)", i + 1, tag, g_cars[i].name, g_cars[i].dailyRate);
        SendMessageW(g_hList, LB_ADDSTRING, 0, (LPARAM)buf);
    }
    if (g_carCount > 0) {
        if (selectIdx < 0) selectIdx = 0;
        if (selectIdx >= g_carCount) selectIdx = g_carCount - 1;
        SendMessageW(g_hList, LB_SETCURSEL, selectIdx, 0);
    }
}

static void SyncAdminFieldsFromSelection(void) {
    if (!IsAdminAccount() || !g_hEditName || !g_hEditRate || !g_hEditIntro) {
        return;
    }
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    if (idx >= DEFAULT_CAR_COUNT && idx < g_carCount) {
        wchar_t rateBuf[32];
        swprintf(rateBuf, 32, L"%d", g_cars[idx].dailyRate);
        SetWindowTextW(g_hEditName, g_cars[idx].name);
        SetWindowTextW(g_hEditRate, rateBuf);
        SetWindowTextW(g_hEditIntro, g_cars[idx].intro);
    } else {
        SetWindowTextW(g_hEditName, L"");
        SetWindowTextW(g_hEditRate, L"");
        SetWindowTextW(g_hEditIntro, L"");
    }
}

static void UpdateCounters(void) {
    wchar_t buf[32];
    swprintf(buf, 32, L"天數：%d 天", g_days);
    SetWindowTextW(g_hDayText, buf);
    swprintf(buf, 32, L"輛數：%d 輛", g_qty);
    SetWindowTextW(g_hCntText, buf);
}

static void ShowAllCarsText(void) {
    wchar_t out[16384];
    size_t pos = 0;
    pos += swprintf(out + pos, 16384 - pos, L"目前共有 %d 款車輛可租借：\r\n\r\n", g_carCount);
    for (int i = 0; i < g_carCount && pos < 15800; i++) {
        const wchar_t *tag = (i >= DEFAULT_CAR_COUNT) ? L"[自訂] " : L"";
        pos += swprintf(out + pos, 16384 - pos, L"%2d. %s%s（NT$ %d / 天）\r\n    簡介：%s\r\n",
                        i + 1, tag, g_cars[i].name, g_cars[i].dailyRate, g_cars[i].intro);
    }
    SetWindowTextW(g_hOut, out);
}

static void ComputeRentPrice(int idx, double *base, double *finalPrice, const wchar_t **note) {
    *base = (double)g_cars[idx].dailyRate * g_days * g_qty;
    *finalPrice = *base;
    *note = L"原價（未達折扣條件）";

    if (g_qty == 1 && g_days >= 7) {
        *finalPrice = (*base) * 0.95;
        *note = L"單車租滿 7 天，享 95 折";
    } else if (g_qty >= 2) {
        *finalPrice = (*base) * 0.95;
        *note = L"多車租借，享 95 折";
    }
}

static void CalculateSelectedRent(void) {
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    wchar_t out[768];
    if (idx < 0 || idx >= g_carCount) {
        SetWindowTextW(g_hOut, L"請先在左側清單點選一款車輛。");
        return;
    }
    double base = 0.0, finalPrice = 0.0;
    const wchar_t *note = L"";
    ComputeRentPrice(idx, &base, &finalPrice, &note);

    swprintf(out, 768,
             L"會員：%s\r\n車款：%s%s\r\n簡介：%s\r\n"
             L"日租：NT$ %d\r\n天數：%d 天｜輛數：%d 輛\r\n"
             L"原價：NT$ %.0f\r\n優惠：%s\r\n應付總額：NT$ %.0f",
             g_currentUser, (idx >= DEFAULT_CAR_COUNT) ? L"[自訂] " : L"",
             g_cars[idx].name, g_cars[idx].intro,
             g_cars[idx].dailyRate, g_days, g_qty,
             base, note, finalPrice);
    SetWindowTextW(g_hOut, out);
}

static void PlaceRentalOrder(HWND hWnd) {
    if (IsAdminAccount()) {
        return;
    }
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= g_carCount) {
        MessageBoxW(hWnd, L"請先在左側清單點選要租借的車輛。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    double base = 0.0, finalPrice = 0.0;
    const wchar_t *note = L"";
    ComputeRentPrice(idx, &base, &finalPrice, &note);

    wchar_t confirmMsg[512];
    swprintf(confirmMsg, 512,
             L"確定要送出以下租車訂單嗎？\n\n"
             L"會員：%s\n車款：%s\n天數：%d 天｜輛數：%d 輛\n"
             L"優惠：%s\n應付總額：NT$ %.0f",
             g_currentUser, g_cars[idx].name, g_days, g_qty, note, finalPrice);

    if (MessageBoxW(hWnd, confirmMsg, L"確認租車下單", MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }

    SYSTEMTIME st;
    GetLocalTime(&st);

    wchar_t record[512];
    swprintf(record, 512, L"%04d-%02d-%02d %02d:%02d | %s | %s | %d天 | %d輛 | NT$ %.0f | %s",
             st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute,
             g_currentUser, g_cars[idx].name, g_days, g_qty, finalPrice, note);

    FILE *fp = fopen(ORDER_FILE, "a");
    if (!fp) {
        MessageBoxW(hWnd, L"無法寫入訂單檔案 orders.txt。", L"錯誤", MB_OK | MB_ICONERROR);
        return;
    }
    char utf8[1024];
    WideCharToMultiByte(CP_UTF8, 0, record, -1, utf8, sizeof(utf8), NULL, NULL);
    fprintf(fp, "%s\n", utf8);
    fclose(fp);

    wchar_t out[768];
    swprintf(out, 768,
             L"租車下單成功！已寫入 %S：\r\n%s",
             ORDER_FILE, record);
    SetWindowTextW(g_hOut, out);
}

static void ShowUserOrders(void) {
    FILE *fp = fopen(ORDER_FILE, "r");
    if (!fp) {
        SetWindowTextW(g_hOut, L"目前尚無任何租車訂單紀錄。");
        return;
    }

    wchar_t prefix[48];
    swprintf(prefix, 48, L"| %s |", g_currentUser);

    wchar_t out[16384];
    size_t pos = 0;
    int count = 0;
    pos += swprintf(out + pos, 16384 - pos, L"會員 %s 的租車訂單紀錄：\r\n", g_currentUser);

    char line[1024];
    while (fgets(line, sizeof(line), fp) && pos < 15800) {
        wchar_t wline[512] = { 0 };
        MultiByteToWideChar(CP_UTF8, 0, line, -1, wline, 512);
        TrimTrailing(wline);
        if (wcslen(wline) == 0) continue;
        if (wcsstr(wline, prefix) != NULL) {
            count++;
            pos += swprintf(out + pos, 16384 - pos, L"%d. %s\r\n", count, wline);
        }
    }
    fclose(fp);

    if (count == 0) {
        swprintf(out, 256, L"會員 %s 目前尚無租車訂單紀錄。", g_currentUser);
    }
    SetWindowTextW(g_hOut, out);
}

static void ShowAllOrdersForAdmin(void) {
    if (!IsAdminAccount()) {
        return;
    }
    FILE *fp = fopen(ORDER_FILE, "r");
    if (!fp) {
        SetWindowTextW(g_hOut, L"目前尚無任何會員的租車訂單紀錄。");
        return;
    }

    wchar_t out[16384];
    size_t pos = 0;
    int count = 0;
    pos += swprintf(out + pos, 16384 - pos, L"全部會員的租車訂單紀錄：\r\n\r\n");

    char line[1024];
    while (fgets(line, sizeof(line), fp) && pos < 15800) {
        wchar_t wline[512] = { 0 };
        MultiByteToWideChar(CP_UTF8, 0, line, -1, wline, 512);
        TrimTrailing(wline);
        if (wcslen(wline) == 0) continue;
        count++;
        pos += swprintf(out + pos, 16384 - pos, L"%d. %s\r\n", count, wline);
    }
    fclose(fp);

    if (count == 0) {
        SetWindowTextW(g_hOut, L"目前尚無任何會員的租車訂單紀錄。");
    } else {
        SetWindowTextW(g_hOut, out);
    }
}

static void SaveNewCar(HWND hWnd) {
    if (!IsAdminAccount() || !g_hEditName || !g_hEditRate || !g_hEditIntro) {
        return;
    }
    wchar_t name[64], rateStr[32], intro[160], out[512];
    GetWindowTextW(g_hEditName, name, 64);
    GetWindowTextW(g_hEditRate, rateStr, 32);
    GetWindowTextW(g_hEditIntro, intro, 160);
    SanitizeSingleLine(name);
    SanitizeSingleLine(intro);
    int rate = _wtoi(rateStr);

    if (g_carCount >= MAX_CARS) {
        MessageBoxW(hWnd, L"車輛數量已達上限。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }
    if (wcslen(name) == 0 || rate <= 0) {
        MessageBoxW(hWnd, L"請輸入車款名稱與大於 0 的日租金。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }
    if (wcschr(name, L',')) {
        MessageBoxW(hWnd, L"車款名稱不可包含半形逗號 (,)。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    const wchar_t *finalIntro = wcslen(intro) > 0 ? intro : DEFAULT_CUSTOM_INTRO;

    wcscpy(g_cars[g_carCount].name, name);
    g_cars[g_carCount].dailyRate = rate;
    wcscpy(g_cars[g_carCount].intro, finalIntro);
    int newIdx = g_carCount;
    g_carCount++;
    RewriteAddedCarsFile();
    RefreshCarList(newIdx);
    SyncAdminFieldsFromSelection();

    swprintf(out, 512, L"已新增並寫入 %S：\r\n%s（NT$ %d / 天）\r\n簡介：%s",
             CAR_FILE, name, rate, finalIntro);
    SetWindowTextW(g_hOut, out);
}

static void UpdateSelectedAddedCar(HWND hWnd) {
    if (!IsAdminAccount() || !g_hEditName || !g_hEditRate || !g_hEditIntro) {
        return;
    }
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    if (idx < DEFAULT_CAR_COUNT || idx >= g_carCount) {
        MessageBoxW(hWnd, L"只能編輯標記為 [自訂] 的已新增車款（預設 25 款不可修改）。",
                    L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    wchar_t name[64], rateStr[32], intro[160], out[512];
    GetWindowTextW(g_hEditName, name, 64);
    GetWindowTextW(g_hEditRate, rateStr, 32);
    GetWindowTextW(g_hEditIntro, intro, 160);
    SanitizeSingleLine(name);
    SanitizeSingleLine(intro);
    int rate = _wtoi(rateStr);

    if (wcslen(name) == 0 || rate <= 0) {
        MessageBoxW(hWnd, L"請輸入車款名稱與大於 0 的日租金。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }
    if (wcschr(name, L',')) {
        MessageBoxW(hWnd, L"車款名稱不可包含半形逗號 (,)。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    const wchar_t *finalIntro = wcslen(intro) > 0 ? intro : DEFAULT_CUSTOM_INTRO;
    wcscpy(g_cars[idx].name, name);
    g_cars[idx].dailyRate = rate;
    wcscpy(g_cars[idx].intro, finalIntro);
    RewriteAddedCarsFile();
    RefreshCarList(idx);
    SyncAdminFieldsFromSelection();

    swprintf(out, 512, L"已更新第 %d 款自訂車輛並寫回 %S：\r\n%s（NT$ %d / 天）\r\n簡介：%s",
             idx + 1, CAR_FILE, name, rate, finalIntro);
    SetWindowTextW(g_hOut, out);
}

static void DeleteSelectedAddedCar(HWND hWnd) {
    if (!IsAdminAccount()) {
        return;
    }
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    if (idx < DEFAULT_CAR_COUNT || idx >= g_carCount) {
        MessageBoxW(hWnd, L"只能刪除標記為 [自訂] 的已新增車款（預設 25 款不可刪除）。",
                    L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    wchar_t removedName[64], confirmMsg[256], out[256];
    wcscpy(removedName, g_cars[idx].name);
    swprintf(confirmMsg, 256, L"確定要刪除自訂車款「%s」嗎？", removedName);
    if (MessageBoxW(hWnd, confirmMsg, L"確認刪除車款", MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }

    for (int i = idx; i < g_carCount - 1; i++) {
        g_cars[i] = g_cars[i + 1];
    }
    g_carCount--;
    RewriteAddedCarsFile();
    RefreshCarList(idx);
    SyncAdminFieldsFromSelection();

    swprintf(out, 256, L"已刪除自訂車款「%s」並更新 %S。", removedName, CAR_FILE);
    SetWindowTextW(g_hOut, out);
}

static LRESULT CALLBACK LoginWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HWND lblUser = CreateWindowW(L"STATIC", L"會員帳號：", WS_CHILD | WS_VISIBLE,
                                     28, 28, 90, 26, hWnd, NULL, NULL, NULL);
        g_hLoginUser = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                       WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                       122, 26, 210, 30, hWnd, (HMENU)ID_LOGIN_USER, NULL, NULL);

        HWND lblPass = CreateWindowW(L"STATIC", L"會員密碼：", WS_CHILD | WS_VISIBLE,
                                     28, 74, 90, 26, hWnd, NULL, NULL, NULL);
        g_hLoginPass = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                       WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL,
                                       122, 72, 210, 30, hWnd, (HMENU)ID_LOGIN_PASS, NULL, NULL);

        HWND lblHint = CreateWindowW(L"STATIC", L"預設帳號：admin / 1234 或 user / 0000",
                                     WS_CHILD | WS_VISIBLE,
                                     28, 114, 310, 22, hWnd, NULL, NULL, NULL);

        HWND bLogin = CreateWindowW(L"BUTTON", L"登入",
                                    WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                    28, 150, 96, 36, hWnd, (HMENU)ID_LOGIN_BTN, NULL, NULL);
        HWND bReg = CreateWindowW(L"BUTTON", L"註冊帳號",
                                  WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                  134, 150, 102, 36, hWnd, (HMENU)ID_REG_BTN, NULL, NULL);
        HWND bExit = CreateWindowW(L"BUTTON", L"離開",
                                   WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                   246, 150, 86, 36, hWnd, (HMENU)ID_LOGIN_EXIT, NULL, NULL);

        SetFontAll(lblUser);
        SetFontAll(g_hLoginUser);
        SetFontAll(lblPass);
        SetFontAll(g_hLoginPass);
        SetFontAll(lblHint);
        SetFontAll(bLogin);
        SetFontAll(bReg);
        SetFontAll(bExit);
        SetFocus(g_hLoginUser);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        wchar_t u[32], p[32];
        if (id == ID_LOGIN_BTN) {
            GetWindowTextW(g_hLoginUser, u, 32);
            GetWindowTextW(g_hLoginPass, p, 32);
            TrimTrailing(u);
            TrimTrailing(p);
            for (int i = 0; i < g_userCount; i++) {
                if (wcscmp(g_users[i].username, u) == 0 && wcscmp(g_users[i].password, p) == 0) {
                    wcscpy(g_currentUser, u);
                    g_loginPassed = 1;
                    DestroyWindow(hWnd);
                    return 0;
                }
            }
            MessageBoxW(hWnd, L"帳號或密碼錯誤，請重新輸入或點選「註冊帳號」。",
                        L"登入失敗", MB_OK | MB_ICONERROR);
            SetFocus(g_hLoginPass);
        } else if (id == ID_REG_BTN) {
            GetWindowTextW(g_hLoginUser, u, 32);
            GetWindowTextW(g_hLoginPass, p, 32);
            TrimTrailing(u);
            TrimTrailing(p);
            if (wcslen(u) == 0 || wcslen(p) == 0) {
                MessageBoxW(hWnd, L"請先輸入要註冊的帳號與密碼。", L"提示", MB_OK | MB_ICONWARNING);
                return 0;
            }
            if (wcschr(u, L',') || wcschr(p, L',')) {
                MessageBoxW(hWnd, L"帳號與密碼不可包含逗號 (,)。", L"提示", MB_OK | MB_ICONWARNING);
                return 0;
            }
            if (g_userCount >= MAX_USERS) {
                MessageBoxW(hWnd, L"會員數量已達上限。", L"提示", MB_OK | MB_ICONWARNING);
                return 0;
            }
            for (int i = 0; i < g_userCount; i++) {
                if (wcscmp(g_users[i].username, u) == 0) {
                    MessageBoxW(hWnd, L"此帳號已存在，請直接登入或更換名稱。", L"提示", MB_OK | MB_ICONWARNING);
                    return 0;
                }
            }
            wcscpy(g_users[g_userCount].username, u);
            wcscpy(g_users[g_userCount].password, p);
            g_userCount++;
            AppendUser(u, p);
            MessageBoxW(hWnd, L"註冊成功並已寫入 users.txt，現在可直接按「登入」。",
                        L"註冊完成", MB_OK | MB_ICONINFORMATION);
        } else if (id == ID_LOGIN_EXIT) {
            DestroyWindow(hWnd);
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

static LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        int isAdmin = IsAdminAccount();
        wchar_t welcome[192];

        g_hEditName = NULL;
        g_hEditRate = NULL;
        g_hEditIntro = NULL;

        if (!isAdmin) {
            int topIds[] = { ID_BTN_LIST, ID_BTN_CALC, ID_BTN_ORDERS, ID_BTN_CLEAR, ID_BTN_LOGOUT, ID_BTN_EXIT };
            const wchar_t *topLabels[] = { L"顯示全部車輛", L"試算租金", L"我的訂單", L"清除結果", L"登出切換帳號", L"離開" };
            int topX[] = { 16, 146, 256, 366, 476, 616 };
            int topW[] = { 122, 102, 102, 102, 132, 130 };
            for (int i = 0; i < 6; i++) {
                HWND b = CreateWindowW(L"BUTTON", topLabels[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       topX[i], 14, topW[i], 36, hWnd, (HMENU)(INT_PTR)topIds[i], NULL, NULL);
                SetFontAll(b);
            }
        } else {
            int topIds[] = { ID_BTN_LIST, ID_BTN_CALC, ID_BTN_ALL_ORDERS, ID_BTN_CLEAR, ID_BTN_LOGOUT, ID_BTN_EXIT };
            const wchar_t *topLabels[] = { L"顯示全部車輛", L"試算租金", L"全部會員訂單", L"清除結果", L"登出切換帳號", L"離開" };
            int topX[] = { 16, 146, 256, 386, 496, 636 };
            int topW[] = { 122, 102, 122, 102, 132, 110 };
            for (int i = 0; i < 6; i++) {
                HWND b = CreateWindowW(L"BUTTON", topLabels[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       topX[i], 14, topW[i], 36, hWnd, (HMENU)(INT_PTR)topIds[i], NULL, NULL);
                SetFontAll(b);
            }
        }

        g_hList = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", NULL,
                                  WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY,
                                  16, 66, 350, 390, hWnd, (HMENU)ID_LIST_CARS, NULL, NULL);
        SetFontAll(g_hList);

        HWND bDayM = CreateWindowW(L"BUTTON", L"- 天", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                   384, 66, 68, 34, hWnd, (HMENU)ID_BTN_DAY_M, NULL, NULL);
        g_hDayText = CreateWindowW(L"STATIC", L"天數：1 天", WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
                                   458, 66, 120, 34, hWnd, (HMENU)ID_STATIC_DAY, NULL, NULL);
        HWND bDayP = CreateWindowW(L"BUTTON", L"+ 天", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                   584, 66, 68, 34, hWnd, (HMENU)ID_BTN_DAY_P, NULL, NULL);

        HWND bCntM = CreateWindowW(L"BUTTON", L"- 輛", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                   384, 110, 68, 34, hWnd, (HMENU)ID_BTN_CNT_M, NULL, NULL);
        g_hCntText = CreateWindowW(L"STATIC", L"輛數：1 輛", WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
                                   458, 110, 120, 34, hWnd, (HMENU)ID_STATIC_CNT, NULL, NULL);
        HWND bCntP = CreateWindowW(L"BUTTON", L"+ 輛", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                   584, 110, 68, 34, hWnd, (HMENU)ID_BTN_CNT_P, NULL, NULL);

        SetFontAll(bDayM);
        SetFontAll(g_hDayText);
        SetFontAll(bDayP);
        SetFontAll(bCntM);
        SetFontAll(g_hCntText);
        SetFontAll(bCntP);

        swprintf(welcome, 192, L"歡迎登入，%s！\r\n請點選左側車輛與上方按鈕開始操作。", g_currentUser);

        if (!isAdmin) {
            HWND bOrder = CreateWindowW(L"BUTTON", L"確認租車下單",
                                        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                        384, 160, 174, 38, hWnd, (HMENU)ID_BTN_ORDER, NULL, NULL);
            HWND bOrders = CreateWindowW(L"BUTTON", L"查詢我的訂單",
                                         WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                         572, 160, 174, 38, hWnd, (HMENU)ID_BTN_ORDERS, NULL, NULL);
            g_hOut = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", welcome,
                                     WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                                     384, 212, 362, 244, hWnd, (HMENU)ID_EDIT_OUT, NULL, NULL);
            SetFontAll(bOrder);
            SetFontAll(bOrders);
        } else {
            HWND lblAdd = CreateWindowW(L"STATIC", L"新增／編輯自訂車款（車名 / 日租）：", WS_CHILD | WS_VISIBLE,
                                        384, 152, 362, 22, hWnd, NULL, NULL, NULL);
            g_hEditName = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                          384, 176, 250, 28, hWnd, (HMENU)ID_EDIT_NAME, NULL, NULL);
            g_hEditRate = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_NUMBER,
                                          642, 176, 104, 28, hWnd, (HMENU)ID_EDIT_RATE, NULL, NULL);
            HWND lblIntro = CreateWindowW(L"STATIC", L"自訂簡介（選填，點選 [自訂] 車款可帶入修改）：", WS_CHILD | WS_VISIBLE,
                                          384, 208, 362, 22, hWnd, NULL, NULL, NULL);
            g_hEditIntro = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                           384, 232, 362, 28, hWnd, (HMENU)ID_EDIT_INTRO, NULL, NULL);
            HWND bSave = CreateWindowW(L"BUTTON", L"儲存新增", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       384, 266, 114, 32, hWnd, (HMENU)ID_BTN_SAVE, NULL, NULL);
            HWND bUpdate = CreateWindowW(L"BUTTON", L"修改選取", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                         508, 266, 114, 32, hWnd, (HMENU)ID_BTN_UPDATE, NULL, NULL);
            HWND bDelete = CreateWindowW(L"BUTTON", L"刪除選取", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                         632, 266, 114, 32, hWnd, (HMENU)ID_BTN_DELETE, NULL, NULL);
            g_hOut = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", welcome,
                                     WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                                     384, 306, 362, 150, hWnd, (HMENU)ID_EDIT_OUT, NULL, NULL);
            SetFontAll(lblAdd);
            SetFontAll(g_hEditName);
            SetFontAll(g_hEditRate);
            SetFontAll(lblIntro);
            SetFontAll(g_hEditIntro);
            SetFontAll(bSave);
            SetFontAll(bUpdate);
            SetFontAll(bDelete);
        }

        SetFontAll(g_hOut);

        LoadAddedCars();
        RefreshCarList(0);
        UpdateCounters();
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_BTN_LIST) {
            ShowAllCarsText();
        } else if (id == ID_BTN_CALC) {
            CalculateSelectedRent();
        } else if (id == ID_BTN_ORDER) {
            PlaceRentalOrder(hWnd);
        } else if (id == ID_BTN_ORDERS) {
            ShowUserOrders();
        } else if (id == ID_BTN_ALL_ORDERS) {
            ShowAllOrdersForAdmin();
        } else if (id == ID_BTN_ADD && IsAdminAccount() && g_hEditName) {
            SetFocus(g_hEditName);
        } else if (id == ID_BTN_CLEAR) {
            SetWindowTextW(g_hOut, L"");
        } else if (id == ID_BTN_LOGOUT) {
            g_wantLogout = 1;
            g_currentUser[0] = L'\0';
            g_days = 1;
            g_qty = 1;
            DestroyWindow(hWnd);
        } else if (id == ID_BTN_EXIT) {
            g_wantLogout = 0;
            DestroyWindow(hWnd);
        } else if (id == ID_BTN_DAY_M && g_days > 1) {
            g_days--;
            UpdateCounters();
            CalculateSelectedRent();
        } else if (id == ID_BTN_DAY_P && g_days < 365) {
            g_days++;
            UpdateCounters();
            CalculateSelectedRent();
        } else if (id == ID_BTN_CNT_M && g_qty > 1) {
            g_qty--;
            UpdateCounters();
            CalculateSelectedRent();
        } else if (id == ID_BTN_CNT_P && g_qty < 20) {
            g_qty++;
            UpdateCounters();
            CalculateSelectedRent();
        } else if (id == ID_BTN_SAVE) {
            SaveNewCar(hWnd);
        } else if (id == ID_BTN_UPDATE) {
            UpdateSelectedAddedCar(hWnd);
        } else if (id == ID_BTN_DELETE) {
            DeleteSelectedAddedCar(hWnd);
        } else if (id == ID_LIST_CARS && HIWORD(wParam) == LBN_SELCHANGE) {
            SyncAdminFieldsFromSelection();
            CalculateSelectedRent();
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR cmdLine, int showCmd) {
    (void)hPrev;
    (void)cmdLine;

    g_hFont = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                          DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                          CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft JhengHei UI");

    LoadUsers();

    const wchar_t *LOGIN_CLASS = L"CarRentalLoginWindow";
    WNDCLASSW lwc = { 0 };
    lwc.lpfnWndProc = LoginWndProc;
    lwc.hInstance = hInst;
    lwc.lpszClassName = LOGIN_CLASS;
    lwc.hCursor = LoadCursor(NULL, IDC_ARROW);
    lwc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&lwc);

    const wchar_t *MAIN_CLASS = L"CarRentalButtonWindow";
    WNDCLASSW mwc = { 0 };
    mwc.lpfnWndProc = MainWndProc;
    mwc.hInstance = hInst;
    mwc.lpszClassName = MAIN_CLASS;
    mwc.hCursor = LoadCursor(NULL, IDC_ARROW);
    mwc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&mwc);

    MSG msg;
    do {
        g_loginPassed = 0;
        g_wantLogout = 0;

        HWND hLogin = CreateWindowExW(0, LOGIN_CLASS, L"會員登入 - 租車系統",
                                      WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                      CW_USEDEFAULT, CW_USEDEFAULT, 378, 240,
                                      NULL, NULL, hInst, NULL);
        if (!hLogin) break;

        ShowWindow(hLogin, showCmd);
        UpdateWindow(hLogin);

        while (GetMessageW(&msg, NULL, 0, 0) > 0) {
            if (!IsDialogMessageW(hLogin, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }

        if (!g_loginPassed) break;

        wchar_t title[96];
        swprintf(title, 96, L"租車系統（按鈕操作版） - 會員：%s", g_currentUser);
        HWND hMain = CreateWindowExW(0, MAIN_CLASS, title,
                                     WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                     CW_USEDEFAULT, CW_USEDEFAULT, 778, 514,
                                     NULL, NULL, hInst, NULL);
        if (!hMain) break;

        ShowWindow(hMain, showCmd);
        UpdateWindow(hMain);

        while (GetMessageW(&msg, NULL, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } while (g_wantLogout);

    if (g_hFont) DeleteObject(g_hFont);
    return 0;
}
