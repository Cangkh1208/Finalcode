#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 100
#define MAX_USERS 100
#define CAR_FILE "added_cars.txt"
#define USER_FILE "users.txt"

/* 登入視窗控制項 ID */
#define ID_LOGIN_USER 301
#define ID_LOGIN_PASS 302
#define ID_LOGIN_BTN  303
#define ID_REG_BTN    304
#define ID_LOGIN_EXIT 305

/* 主視窗控制項 ID */
#define ID_BTN_LIST   101
#define ID_BTN_CALC   102
#define ID_BTN_ADD    103
#define ID_BTN_CLEAR  104
#define ID_BTN_LOGOUT 105
#define ID_BTN_EXIT   106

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

typedef struct {
    wchar_t name[64];
    int dailyRate;
} Car;

typedef struct {
    wchar_t username[32];
    wchar_t password[32];
} User;

static Car g_cars[MAX_CARS] = {
    { L"Toyota Vios", 1200 },
    { L"Toyota Yaris", 1250 },
    { L"Toyota Corolla Altis", 1500 },
    { L"Toyota Corolla Cross", 1800 },
    { L"Toyota RAV4", 2200 },
    { L"Toyota Camry", 2400 },
    { L"Toyota Sienta", 1900 },
    { L"Honda Fit", 1300 },
    { L"Honda Civic", 1750 },
    { L"Honda HR-V", 1850 },
    { L"Honda CR-V", 2300 },
    { L"Nissan Tiida", 1250 },
    { L"Nissan Sentra", 1550 },
    { L"Nissan Kicks", 1700 },
    { L"Nissan X-Trail", 2250 },
    { L"Mazda 2", 1300 },
    { L"Mazda 3", 1650 },
    { L"Mazda CX-30", 1900 },
    { L"Mazda CX-5", 2300 },
    { L"Ford Focus", 1600 },
    { L"Ford Kuga", 2150 },
    { L"Hyundai Venue", 1650 },
    { L"Hyundai Tucson L", 2200 },
    { L"Mitsubishi Colt Plus", 1150 },
    { L"Suzuki Swift", 1350 }
};

static User g_users[MAX_USERS] = {
    { L"admin", L"1234" },
    { L"user", L"0000" }
};

static int g_carCount = 25;
static int g_carsLoaded = 0;
static int g_userCount = 2;
static int g_days = 1;
static int g_qty = 1;
static int g_loginPassed = 0;
static int g_wantLogout = 0;
static wchar_t g_currentUser[32] = L"";

static HWND g_hLoginUser, g_hLoginPass;
static HWND g_hList, g_hDayText, g_hCntText, g_hEditName, g_hEditRate, g_hOut;
static HFONT g_hFont;

static int IsUserAccount(void) {
    return wcscmp(g_currentUser, L"user") == 0;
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
    char line[128];
    if (!fp) return;
    while (fgets(line, sizeof(line), fp) && g_carCount < MAX_CARS) {
        char *sep = strchr(line, ',');
        if (!sep) continue;
        *sep = '\0';
        int rate = atoi(sep + 1);
        if (rate <= 0) continue;
        MultiByteToWideChar(CP_UTF8, 0, line, -1, g_cars[g_carCount].name, 64);
        TrimTrailing(g_cars[g_carCount].name);
        g_cars[g_carCount].dailyRate = rate;
        g_carCount++;
    }
    fclose(fp);
}

static void AppendAddedCar(const wchar_t *wname, int rate) {
    FILE *fp = fopen(CAR_FILE, "a");
    char utf8[192];
    if (!fp) return;
    WideCharToMultiByte(CP_UTF8, 0, wname, -1, utf8, sizeof(utf8), NULL, NULL);
    fprintf(fp, "%s,%d\n", utf8, rate);
    fclose(fp);
}

static void RefreshCarList(void) {
    wchar_t buf[128];
    SendMessageW(g_hList, LB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_carCount; i++) {
        swprintf(buf, 128, L"%2d. %s  (NT$ %d / 天)", i + 1, g_cars[i].name, g_cars[i].dailyRate);
        SendMessageW(g_hList, LB_ADDSTRING, 0, (LPARAM)buf);
    }
    if (g_carCount > 0) {
        SendMessageW(g_hList, LB_SETCURSEL, 0, 0);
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
    wchar_t out[8192];
    size_t pos = 0;
    pos += swprintf(out + pos, 8192 - pos, L"目前共有 %d 款車輛可租借：\r\n", g_carCount);
    for (int i = 0; i < g_carCount && pos < 8000; i++) {
        pos += swprintf(out + pos, 8192 - pos, L"%2d. %-22s NT$ %d / 天\r\n",
                        i + 1, g_cars[i].name, g_cars[i].dailyRate);
    }
    SetWindowTextW(g_hOut, out);
}

static void CalculateSelectedRent(void) {
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    wchar_t out[512];
    if (idx < 0 || idx >= g_carCount) {
        SetWindowTextW(g_hOut, L"請先在左側清單點選一款車輛。");
        return;
    }
    double base = (double)g_cars[idx].dailyRate * g_days * g_qty;
    double finalPrice = base;
    const wchar_t *note = L"原價（未達折扣條件）";

    if (g_qty == 1 && g_days >= 7) {
        finalPrice = base * 0.95;
        note = L"單車租滿 7 天，享 95 折";
    } else if (g_qty >= 2) {
        finalPrice = base * 0.95;
        note = L"多車租借，享 95 折";
    }

    swprintf(out, 512,
             L"會員：%s\r\n車款：%s\r\n日租：NT$ %d\r\n天數：%d 天｜輛數：%d 輛\r\n"
             L"原價：NT$ %.0f\r\n優惠：%s\r\n應付總額：NT$ %.0f",
             g_currentUser, g_cars[idx].name, g_cars[idx].dailyRate, g_days, g_qty,
             base, note, finalPrice);
    SetWindowTextW(g_hOut, out);
}

static void SaveNewCar(HWND hWnd) {
    if (IsUserAccount() || !g_hEditName || !g_hEditRate) {
        return;
    }
    wchar_t name[64], rateStr[32], out[256];
    GetWindowTextW(g_hEditName, name, 64);
    GetWindowTextW(g_hEditRate, rateStr, 32);
    TrimTrailing(name);
    int rate = _wtoi(rateStr);

    if (g_carCount >= MAX_CARS) {
        MessageBoxW(hWnd, L"車輛數量已達上限。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }
    if (wcslen(name) == 0 || rate <= 0) {
        MessageBoxW(hWnd, L"請輸入車款名稱與大於 0 的日租金。", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    wcscpy(g_cars[g_carCount].name, name);
    g_cars[g_carCount].dailyRate = rate;
    g_carCount++;
    AppendAddedCar(name, rate);
    RefreshCarList();
    SendMessageW(g_hList, LB_SETCURSEL, g_carCount - 1, 0);
    SetWindowTextW(g_hEditName, L"");
    SetWindowTextW(g_hEditRate, L"");

    swprintf(out, 256, L"已新增並寫入 %S：\r\n%s（NT$ %d / 天）", CAR_FILE, name, rate);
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
        int hideAdd = IsUserAccount();
        wchar_t welcome[128];

        g_hEditName = NULL;
        g_hEditRate = NULL;

        if (hideAdd) {
            int topIds[] = { ID_BTN_LIST, ID_BTN_CALC, ID_BTN_CLEAR, ID_BTN_LOGOUT, ID_BTN_EXIT };
            const wchar_t *topLabels[] = { L"顯示全部車輛", L"試算租金", L"清除結果", L"登出切換帳號", L"離開" };
            int topX[] = { 16, 166, 316, 466, 616 };
            int topW[] = { 138, 138, 138, 138, 130 };
            for (int i = 0; i < 5; i++) {
                HWND b = CreateWindowW(L"BUTTON", topLabels[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       topX[i], 14, topW[i], 36, hWnd, (HMENU)(INT_PTR)topIds[i], NULL, NULL);
                SetFontAll(b);
            }
        } else {
            int topIds[] = { ID_BTN_LIST, ID_BTN_CALC, ID_BTN_ADD, ID_BTN_CLEAR, ID_BTN_LOGOUT, ID_BTN_EXIT };
            const wchar_t *topLabels[] = { L"顯示全部車輛", L"試算租金", L"聚焦新增欄位", L"清除結果", L"登出切換帳號", L"離開" };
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

        swprintf(welcome, 128, L"歡迎登入，%s！\r\n請點選左側車輛與上方按鈕開始操作。", g_currentUser);

        if (hideAdd) {
            g_hOut = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", welcome,
                                     WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                                     384, 160, 362, 296, hWnd, (HMENU)ID_EDIT_OUT, NULL, NULL);
        } else {
            HWND lblAdd = CreateWindowW(L"STATIC", L"新增車輛（車款名稱 / 日租金）：", WS_CHILD | WS_VISIBLE,
                                        384, 160, 340, 24, hWnd, NULL, NULL, NULL);
            g_hEditName = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                          384, 188, 180, 30, hWnd, (HMENU)ID_EDIT_NAME, NULL, NULL);
            g_hEditRate = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_NUMBER,
                                          572, 188, 80, 30, hWnd, (HMENU)ID_EDIT_RATE, NULL, NULL);
            HWND bSave = CreateWindowW(L"BUTTON", L"儲存新增", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       660, 186, 86, 34, hWnd, (HMENU)ID_BTN_SAVE, NULL, NULL);
            g_hOut = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", welcome,
                                     WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                                     384, 236, 362, 220, hWnd, (HMENU)ID_EDIT_OUT, NULL, NULL);
            SetFontAll(lblAdd);
            SetFontAll(g_hEditName);
            SetFontAll(g_hEditRate);
            SetFontAll(bSave);
        }

        SetFontAll(g_hOut);

        LoadAddedCars();
        RefreshCarList();
        UpdateCounters();
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_BTN_LIST) {
            ShowAllCarsText();
        } else if (id == ID_BTN_CALC) {
            CalculateSelectedRent();
        } else if (id == ID_BTN_ADD && !IsUserAccount() && g_hEditName) {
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
        } else if (id == ID_LIST_CARS && HIWORD(wParam) == LBN_SELCHANGE) {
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
