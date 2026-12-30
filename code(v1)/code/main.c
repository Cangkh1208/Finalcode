#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAR_CAPACITY 64
#define MAX_RENTALS 10
#define MIN_DISCOUNT_DAYS 7
#define DISCOUNT_RATE 0.95

#define BRAND_LEN 32
#define MODEL_LEN 64
#define DESC_LEN 512

#define ADDED_CARS_FILE "added_cars.txt"

typedef enum {
    ROLE_NONE = 0,
    ROLE_USER,
    ROLE_ADMIN
} UserRole;

typedef enum {
    SESSION_LOGOUT = 0,
    SESSION_EXIT = 1
} SessionAction;

typedef struct {
    int code;
    char brand[BRAND_LEN];
    char model[MODEL_LEN];
    double daily_rate;
    char description[DESC_LEN];
} Car;

typedef struct {
    int car_index;
    int start_day;
    int end_day;
    int days;
    double base_amount;
    double discounted_amount;
} RentalRecord;

typedef struct {
    const char* username;
    const char* password;
    UserRole role;
} Account;

static const Account ACCOUNTS[] = {
    {"201", "123", ROLE_ADMIN},
    {"202", "456", ROLE_USER}
};
static const int ACCOUNT_COUNT = (int)(sizeof(ACCOUNTS) / sizeof(ACCOUNTS[0]));

static const char* DEFAULT_BRANDS[5] = {
    "賓士AMG", "BMW", "TOYOTA", "Lexus", "Audi"
};

static const Car INITIAL_CARS[] = {
    {101, "賓士AMG", "C-class C300", 20000,
     "Mercedes-AMG C 43 4MATIC 也是性能迷的優質選擇，M139 四缸引擎搭配 9G 變速箱與 4MATIC 全時四驅，0-100km/h 約 4.6 秒。"},
    {102, "賓士AMG", "E-class E300", 25000,
     "車艙隔音表現優異，2.0 升直 4 渦輪搭配 48V 輕油電，最高輸出 258 (+23) hp / 40.8kgm，搭配 9G-TRONIC 變速箱。"},
    {103, "賓士AMG", "S-class S500", 30000,
     "旗艦房車配置導引光纖環景照明與音響系統，兼顧後座舒適度與豪華質感。"},
    {104, "賓士AMG", "E-class E63s", 50000,
     "兼具節能與性能表現，支援多種行車模式切換與 9G-TRONIC 變速箱。"},
    {105, "賓士AMG", "Maybach S580", 100000,
     "標配 3D 儀錶板、OLED 觸控螢幕與 Nappa 真皮座椅，V8 引擎搭配 48V 輕油電，0-100km/h 4.8 秒。"},

    {201, "BMW", "330i M-sport", 15000,
     "TwinPower Turbo 汽油引擎搭配 Steptronic 八速手自排，245 匹馬力 / 40.8kgm，0-100km/h 5.9 秒。"},
    {202, "BMW", "430i M-sport", 25000,
     "TwinPower Turbo 直列 4 缸引擎，245 匹馬力 / 40.8kgm，運動化底盤調校。"},
    {203, "BMW", "530i M-sport", 30000,
     "導入 48V 高效複合動力與 eBoost 輔助，252 匹馬力 / 35.7kgm，0-100km/h 6.4 秒。"},
    {204, "BMW", "740i M-sport", 40000,
     "旗艦房車級距，強調動力延展性、後座舒適度與操控質感。"},
    {205, "BMW", "M5 M-sport", 50000,
     "高性能運動房車代表，精準轉向與強化煞車，兼顧日常代步與激烈操駕。"},

    {301, "TOYOTA", "RAV4休旅車", 6500,
     "2.5L Dynamic Force Hybrid 搭配 E-CVT，綜效馬力 218 匹，配備 TSS 2.0 智動駕駛輔助。"},
    {302, "TOYOTA", "Altis轎車", 5000,
     "車體剛性與底盤支撐穩定，家用通勤與長途皆宜。"},
    {303, "TOYOTA", "Vios轎車", 4000,
     "主打經濟省油與都會靈活度，配備 VSC、TRC、HAC 等安全輔助。"},
    {304, "TOYOTA", "Alphard", 15000,
     "2.5 升 Hybrid 油電複合動力，提供寬敞舒適的商務與家庭乘載空間。"},
    {305, "TOYOTA", "GR Supra", 30000,
     "前置後驅雙門跑車，主打純粹操駕樂趣。"},

    {401, "Lexus", "NX 450h+ F sport", 20000,
     "插電式油電複合動力搭配 E-Four AWD，兼顧純電通勤與性能。"},
    {402, "Lexus", "ES 300h旗艦版", 30000,
     "GA-K 底盤搭配 2.5 Hybrid 動力，主打靜謐與平順行路質感。"},
    {403, "Lexus", "LS 500h旗艦版", 45000,
     "綜效馬力 359hp，0-100km/h 5.4 秒，搭配後座尊爵舒適配備。"},
    {404, "Lexus", "LM 500h", 50000,
     "2.4L 渦輪油電複合動力搭配 Direct 4 電子式四輪傳動，層峰級後座空間。"},
    {405, "Lexus", "RC F Track Edition", 55000,
     "5.0 升自然進氣 V8 引擎，464 hp，0-100km/h 4.3 秒。"},

    {501, "Audi", "A4 Sedan", 15000,
     "數位座艙與 MMI 導航系統，兼具質感與科技感。"},
    {502, "Audi", "A8", 40000,
     "V6/V8 渦輪動力與 48V 輕油電，搭配 quattro 智慧型恆時四驅。"},
    {503, "Audi", "Q5 Sportback", 25000,
     "斜背跑旅造型與 quattro ultra，兼顧空間機能與靈活操控。"},
    {504, "Audi", "Q8 Sportback", 35000,
     "純電跑旅定位，高續航與多馬達扭力分配科技。"},
    {505, "Audi", "R8 Coupe V10", 120000,
     "5.2 升 V10 中置引擎，620hp，0-100km/h 3.1 秒。"}
};
static const int INITIAL_CAR_COUNT = (int)(sizeof(INITIAL_CARS) / sizeof(INITIAL_CARS[0]));

typedef struct {
    Car* items;
    int count;
    int capacity;
} CarCatalog;

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void flush_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void pause_enter(const char* msg) {
    printf("%s", msg);
    flush_stdin();
}

int read_int(const char* prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            flush_stdin();
            return value;
        }
        printf("輸入無效，請輸入整數。\n");
        flush_stdin();
    }
}

double read_double(const char* prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1 && value > 0) {
            flush_stdin();
            return value;
        }
        printf("輸入無效，請輸入大於 0 的數字。\n");
        flush_stdin();
    }
}

void read_line(const char* prompt, char* buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
}

void strip_newline(char* buf) {
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[len - 1] = '\0';
        len--;
    }
}

int find_car_index_by_code(const CarCatalog* cat, int code) {
    for (int i = 0; i < cat->count; ++i) {
        if (cat->items[i].code == code) {
            return i;
        }
    }
    return -1;
}

int catalog_add_car(CarCatalog* cat, Car new_car) {
    if (cat->count >= cat->capacity) {
        int new_cap = cat->capacity * 2;
        Car* resized = (Car*)realloc(cat->items, sizeof(Car) * (size_t)new_cap);
        if (resized == NULL) {
            return 0;
        }
        cat->items = resized;
        cat->capacity = new_cap;
    }
    cat->items[cat->count++] = new_car;
    return 1;
}

/* 將管理員新增的單一車輛附加寫入檔案 */
int save_added_car_to_file(const Car* car) {
    FILE* fptr = fopen(ADDED_CARS_FILE, "a");
    if (fptr == NULL) {
        return 0;
    }

    fprintf(fptr, "%d\n%s\n%s\n%.2f\n%s\n",
        car->code,
        car->brand,
        car->model,
        car->daily_rate,
        car->description);

    fclose(fptr);
    return 1;
}

/* 程式啟動時從檔案載入先前新增的車輛 */
void load_added_cars_from_file(CarCatalog* cat) {
    FILE* fptr = fopen(ADDED_CARS_FILE, "r");
    if (fptr == NULL) {
        return;
    }

    char line[64];
    Car car;

    while (fgets(line, sizeof(line), fptr) != NULL) {
        strip_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        car.code = atoi(line);

        if (fgets(car.brand, sizeof(car.brand), fptr) == NULL) break;
        strip_newline(car.brand);

        if (fgets(car.model, sizeof(car.model), fptr) == NULL) break;
        strip_newline(car.model);

        if (fgets(line, sizeof(line), fptr) == NULL) break;
        car.daily_rate = atof(line);

        if (fgets(car.description, sizeof(car.description), fptr) == NULL) break;
        strip_newline(car.description);

        if (find_car_index_by_code(cat, car.code) < 0) {
            catalog_add_car(cat, car);
        }
    }

    fclose(fptr);
}

int catalog_init(CarCatalog* cat) {
    cat->capacity = INITIAL_CAR_CAPACITY;
    cat->count = 0;
    cat->items = (Car*)malloc(sizeof(Car) * (size_t)cat->capacity);
    if (cat->items == NULL) {
        return 0;
    }
    for (int i = 0; i < INITIAL_CAR_COUNT; ++i) {
        cat->items[cat->count++] = INITIAL_CARS[i];
    }

    load_added_cars_from_file(cat);
    return 1;
}

void catalog_free(CarCatalog* cat) {
    free(cat->items);
    cat->items = NULL;
    cat->count = 0;
    cat->capacity = 0;
}

int collect_brands(const CarCatalog* cat, char brands[][BRAND_LEN], int max_brands) {
    int brand_count = 0;
    for (int i = 0; i < 5 && brand_count < max_brands; ++i) {
        snprintf(brands[brand_count++], BRAND_LEN, "%s", DEFAULT_BRANDS[i]);
    }
    for (int i = 0; i < cat->count; ++i) {
        int exists = 0;
        for (int b = 0; b < brand_count; ++b) {
            if (strcmp(brands[b], cat->items[i].brand) == 0) {
                exists = 1;
                break;
            }
        }
        if (!exists && brand_count < max_brands) {
            snprintf(brands[brand_count++], BRAND_LEN, "%s", cat->items[i].brand);
        }
    }
    return brand_count;
}

UserRole login_prompt(char* out_user, size_t user_size) {
    while (1) {
        clear_screen();
        printf("=== 買到賺到租車公司 - 帳號登入 ===\n");
        printf("管理員：201 / 123    使用者：202 / 456\n\n");

        char username[64];
        char password[64];
        read_line("帳號：", username, sizeof(username));
        read_line("密碼：", password, sizeof(password));

        for (int i = 0; i < ACCOUNT_COUNT; ++i) {
            if (strcmp(username, ACCOUNTS[i].username) == 0 &&
                strcmp(password, ACCOUNTS[i].password) == 0) {
                snprintf(out_user, user_size, "%s", ACCOUNTS[i].username);
                return ACCOUNTS[i].role;
            }
        }

        printf("\n帳號或密碼錯誤，請再試一次。\n");
        pause_enter("按 Enter 繼續...");
    }
}

void list_all_cars(const CarCatalog* cat) {
    printf("\n%-8s %-14s %-24s %10s\n", "代碼", "品牌", "車型", "日租費");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < cat->count; ++i) {
        printf("%-8d %-14s %-24s %9.0f元\n",
            cat->items[i].code,
            cat->items[i].brand,
            cat->items[i].model,
            cat->items[i].daily_rate);
    }
}

void admin_add_car_flow(CarCatalog* cat) {
    clear_screen();
    printf("=== 管理員：新增車輛與說明 ===\n\n");

    Car car;
    while (1) {
        car.code = read_int("請輸入車輛代碼（例如 601）：");
        if (find_car_index_by_code(cat, car.code) >= 0) {
            printf("此代碼已存在，請換一個。\n");
        }
        else {
            break;
        }
    }

    read_line("請輸入品牌（例如 Porsche）：", car.brand, sizeof(car.brand));
    read_line("請輸入車型（例如 911 Carrera）：", car.model, sizeof(car.model));
    car.daily_rate = read_double("請輸入日租價格（元）：");
    read_line("請輸入車輛說明：", car.description, sizeof(car.description));

    if (car.brand[0] == '\0' || car.model[0] == '\0') {
        printf("\n品牌與車型不可為空，已取消新增。\n");
        pause_enter("按 Enter 返回...");
        return;
    }

    if (catalog_add_car(cat, car)) {
        if (save_added_car_to_file(&car)) {
            printf("\n新增成功並已儲存至 %s！[%d] %s %s（%.0f元/日）已上架。\n",
                ADDED_CARS_FILE, car.code, car.brand, car.model, car.daily_rate);
        }
        else {
            printf("\n車輛已加入本次記憶體，但寫入檔案 %s 失敗。\n", ADDED_CARS_FILE);
        }
    }
    else {
        printf("\n記憶體配置失敗，新增車輛失敗。\n");
    }
    pause_enter("按 Enter 返回...");
}

SessionAction admin_menu(CarCatalog* cat, const char* username) {
    while (1) {
        clear_screen();
        printf("=== 管理員模式（帳號：%s） ===\n", username);
        printf("1. 查看目前所有車輛\n");
        printf("2. 新增車輛種類與說明\n");
        printf("3. 登出並切換帳號\n");
        printf("0. 離開系統\n");

        int choice = read_int("請選擇：");
        if (choice == 1) {
            clear_screen();
            printf("=== 車輛總覽（共 %d 台） ===\n", cat->count);
            list_all_cars(cat);
            pause_enter("\n按 Enter 返回...");
        }
        else if (choice == 2) {
            admin_add_car_flow(cat);
        }
        else if (choice == 3) {
            return SESSION_LOGOUT;
        }
        else if (choice == 0) {
            return SESSION_EXIT;
        }
        else {
            printf("無效選項。\n");
            pause_enter("按 Enter 繼續...");
        }
    }
}

void show_welcome(void) {
    clear_screen();
    printf("\n   歡迎光臨買到賺到租車公司\n");
    printf("\n\t本店提供多種車型可以讓您租賃，無論是家庭轎車、寬敞休旅車或性能跑車，這裡都有提供！\n\n");
    read_int("\t繼續請按 1\n\t輸入=>");
}

void show_catalog_and_descriptions(const CarCatalog* cat) {
    char brands[32][BRAND_LEN];
    int brand_count = collect_brands(cat, brands, 32);

    int outer_choice = 2;
    do {
        clear_screen();
        printf("產品介紹:\n\n\t本店有的車子品牌如下:\n\n");
        for (int b = 0; b < brand_count; ++b) {
            printf("\t   選擇介紹: %-14s 請按 => %d\n", brands[b], 11 + b);
        }

        int brand_choice = read_int("\n輸入介紹品牌=>");
        int brand_idx = brand_choice - 11;
        if (brand_idx < 0 || brand_idx >= brand_count) {
            printf("\t無此品牌代碼。\n");
            pause_enter("\t按 Enter 重新選擇...");
            outer_choice = 2;
            continue;
        }

        int indices[64];
        int match_count = 0;
        for (int i = 0; i < cat->count && match_count < 64; ++i) {
            if (strcmp(cat->items[i].brand, brands[brand_idx]) == 0) {
                indices[match_count++] = i;
            }
        }

        int model_nav = 3;
        do {
            clear_screen();
            printf("產品介紹 - %s:\n\n", brands[brand_idx]);
            for (int m = 0; m < match_count; ++m) {
                const Car* c = &cat->items[indices[m]];
                printf("\t   (%d) %-24s (代碼 %d) 請按 => %d\n",
                    m + 1, c->model, c->code, 21 + m);
            }

            int model_choice = read_int("\n輸入介紹車種=>");
            int model_idx = model_choice - 21;
            clear_screen();
            if (model_idx >= 0 && model_idx < match_count) {
                const Car* c = &cat->items[indices[model_idx]];
                printf("\n\t【%s %s】（代碼 %d｜日租 %.0f 元）\n\n",
                    c->brand, c->model, c->code, c->daily_rate);
                printf("\t%s\n\n", c->description);
            }
            else {
                printf("\n\t無此車種代碼。\n\n");
            }

            printf("\t返回選擇品牌請按 2\n");
            printf("\t返回選擇車種請按 3\n");
            model_nav = read_int("\t輸入=>");
        } while (model_nav == 3);

        clear_screen();
        printf("\t繼續進入價格表請按 1\n");
        printf("\t返回品牌介紹請按 2\n");
        outer_choice = read_int("\t輸入=>");
    } while (outer_choice == 2);
}

static const Car* find_car_by_brand_slot(const CarCatalog* cat, const char* brand, int slot) {
    int seen = 0;
    for (int i = 0; i < cat->count; ++i) {
        if (strcmp(cat->items[i].brand, brand) == 0) {
            if (seen == slot) {
                return &cat->items[i];
            }
            seen++;
        }
    }
    return NULL;
}

void show_price_table(const CarCatalog* cat) {
    clear_screen();
    printf("產品價格:\n\n");
    printf("*************************************************************************************************************************\n");
    printf("* 賓士AMG               * BMW                   * TOYOTA                * Lexus                 * Audi                  *\n");
    printf("*************************************************************************************************************************\n");

    for (int slot = 0; slot < 5; ++slot) {
        const Car* c0 = find_car_by_brand_slot(cat, "賓士AMG", slot);
        const Car* c1 = find_car_by_brand_slot(cat, "BMW", slot);
        const Car* c2 = find_car_by_brand_slot(cat, "TOYOTA", slot);
        const Car* c3 = find_car_by_brand_slot(cat, "Lexus", slot);
        const Car* c4 = find_car_by_brand_slot(cat, "Audi", slot);
        const Car* row[5] = { c0, c1, c2, c3, c4 };

        for (int b = 0; b < 5; ++b) {
            if (row[b] != NULL) {
                printf("* %-14.14s %6.0f ", row[b]->model, row[b]->daily_rate);
            }
            else {
                printf("*                       ");
            }
        }
        printf("*\n");

        for (int b = 0; b < 5; ++b) {
            if (row[b] != NULL) {
                printf("* 代碼: %-16d", row[b]->code);
            }
            else {
                printf("*                       ");
            }
        }
        printf("*\n");
        printf("*************************************************************************************************************************\n");
    }

    int extra_printed = 0;
    for (int i = 0; i < cat->count; ++i) {
        const Car* c = &cat->items[i];
        int is_default_brand = 0;
        for (int b = 0; b < 5; ++b) {
            if (strcmp(c->brand, DEFAULT_BRANDS[b]) == 0) {
                is_default_brand = 1;
                break;
            }
        }
        int slot_in_default = -1;
        if (is_default_brand) {
            int seen = 0;
            for (int j = 0; j <= i; ++j) {
                if (strcmp(cat->items[j].brand, c->brand) == 0) {
                    if (j == i) slot_in_default = seen;
                    seen++;
                }
            }
        }
        if (!is_default_brand || slot_in_default >= 5) {
            if (!extra_printed) {
                printf("\n\t其他新增車輛：\n");
                extra_printed = 1;
            }
            printf("\t[%d] %s %s - %.0f元/日\n", c->code, c->brand, c->model, c->daily_rate);
        }
    }

    printf("\n\t租滿 %d 天以上，該車享 %.0f 折優惠！\n", MIN_DISCOUNT_DAYS, DISCOUNT_RATE * 100);
    printf("\t租滿 2 台或以上，總金額再享 %.0f 折優惠！\n\n", DISCOUNT_RATE * 100);
    read_int("\t繼續租車請按 1\n\t輸入=>");
}

void print_december_calendar(void) {
    printf("\n\t\t\t\t\t 2026年 12月\n\n");
    printf("\t\t星期日 | 星期一 | 星期二 | 星期三 | 星期四 | 星期五 | 星期六\n");
    printf("\t\t                   1         2        3        4        5\n\n");
    printf("\t\t   6       7       8         9        10       11       12\n\n");
    printf("\t\t   13      14      15        16       17       18       19\n\n");
    printf("\t\t   20      21      22        23       24       25       26\n\n");
    printf("\t\t   27      28      29        30       31                  \n\n");
}

int rent_cars(const CarCatalog* cat, RentalRecord records[MAX_RENTALS]) {
    int count = 0;

    while (count < MAX_RENTALS) {
        clear_screen();
        printf("=== 租車選購（目前已選 %d / %d 台） ===\n", count, MAX_RENTALS);
        list_all_cars(cat);

        int code = read_int("\n請選擇出租車輛代碼（輸入 0 前往結帳）：");
        if (code == 0) {
            break;
        }

        int car_idx = find_car_index_by_code(cat, code);
        if (car_idx < 0) {
            printf("查無此車輛代碼。\n");
            pause_enter("按 Enter 重新輸入...");
            continue;
        }

        print_december_calendar();
        int start_day = read_int("請選擇 12 月開始租借日 (1-31)：");
        int end_day = read_int("請選擇 12 月歸還日 (1-31)：");
        if (start_day < 1 || start_day > 31 || end_day < start_day || end_day > 31) {
            printf("日期範圍不合法。\n");
            pause_enter("按 Enter 重新選擇...");
            continue;
        }

        int days = end_day - start_day + 1;
        double base_amount = cat->items[car_idx].daily_rate * days;
        double discounted_amount = (days >= MIN_DISCOUNT_DAYS)
            ? base_amount * DISCOUNT_RATE
            : base_amount;

        RentalRecord rec = {
            .car_index = car_idx,
            .start_day = start_day,
            .end_day = end_day,
            .days = days,
            .base_amount = base_amount,
            .discounted_amount = discounted_amount
        };
        records[count++] = rec;

        printf("\n已加入：%s %s（12/%d ~ 12/%d，%d 天，%.0f 元）\n",
            cat->items[car_idx].brand, cat->items[car_idx].model,
            start_day, end_day, days, discounted_amount);

        if (count >= MAX_RENTALS) {
            pause_enter("已達租車上限，按 Enter 前往結帳...");
            break;
        }

        int action = read_int("繼續租車請按 1，結帳請按 2：");
        if (action == 2) {
            break;
        }
    }

    return count;
}

void checkout(const CarCatalog* cat, const RentalRecord records[MAX_RENTALS], int count) {
    clear_screen();
    printf("=== 結帳明細 ===\n");
    if (count == 0) {
        printf("本次未租借任何車輛。\n");
        pause_enter("\n按 Enter 返回主選單...");
        return;
    }

    double subtotal = 0.0;
    for (int i = 0; i < count; ++i) {
        const RentalRecord* r = &records[i];
        const Car* c = &cat->items[r->car_index];
        printf("%d. [%d] %s %s｜12/%d ~ 12/%d（%d 天）｜原價 %.0f 元",
            i + 1, c->code, c->brand, c->model,
            r->start_day, r->end_day, r->days, r->base_amount);
        if (r->days >= MIN_DISCOUNT_DAYS) {
            printf(" -> 單車95折 %.0f 元", r->discounted_amount);
        }
        printf("\n");
        subtotal += r->discounted_amount;
    }

    double final_total = (count >= 2) ? subtotal * DISCOUNT_RATE : subtotal;
    printf("------------------------------------------------------------\n");
    printf("共租 %d 台｜小計 %.0f 元", count, subtotal);
    if (count >= 2) {
        printf("｜多車95折後總計 %.0f 元\n", final_total);
    }
    else {
        printf("｜應付總計 %.0f 元\n", final_total);
    }
    printf("有問題隨時可以打電話諮詢，謝謝光臨！\n");
    pause_enter("\n按 Enter 返回主選單...");
}

SessionAction user_menu(const CarCatalog* cat, const char* username) {
    while (1) {
        clear_screen();
        printf("=== 使用者模式（帳號：%s） ===\n", username);
        printf("1. 歡迎頁與品牌/車款介紹\n");
        printf("2. 查看星號價格表並開始租車\n");
        printf("3. 登出並切換帳號\n");
        printf("0. 離開系統\n");

        int choice = read_int("請選擇：");
        if (choice == 1) {
            show_welcome();
            show_catalog_and_descriptions(cat);
            show_price_table(cat);
        }
        else if (choice == 2) {
            RentalRecord records[MAX_RENTALS];
            show_price_table(cat);
            int rented_count = rent_cars(cat, records);
            checkout(cat, records, rented_count);
        }
        else if (choice == 3) {
            return SESSION_LOGOUT;
        }
        else if (choice == 0) {
            return SESSION_EXIT;
        }
        else {
            printf("無效選項。\n");
            pause_enter("按 Enter 繼續...");
        }
    }
}

int main(void) {
    CarCatalog catalog;
    if (!catalog_init(&catalog)) {
        printf("初始化車輛清單失敗。\n");
        return 1;
    }

    while (1) {
        char current_user[64] = { 0 };
        UserRole role = login_prompt(current_user, sizeof(current_user));
        SessionAction action = SESSION_LOGOUT;

        if (role == ROLE_ADMIN) {
            action = admin_menu(&catalog, current_user);
        }
        else if (role == ROLE_USER) {
            action = user_menu(&catalog, current_user);
        }

        if (action == SESSION_EXIT) {
            break;
        }
    }

    catalog_free(&catalog);
    return 0;
}