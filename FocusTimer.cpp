// Focus Timer - Етапи 1-7
// Консоль, годинник, меню, таймер фокусування, Pomodoro, секундомір,
// кольори, смуга прогресу, покращене введення

#include <iostream>   // cout, cin - введення і виведення
#include <iomanip>    // setw, setfill - форматування чисел
#include <ctime>      // time, localtime_s - системна дата і час
#include <chrono>     // steady_clock - точний вимір часу
#include <thread>     // this_thread::sleep_for - пауза
#include <string>     // string - текст
#include <clocale>    // setlocale - локаль програми
#include <conio.h>    // _kbhit, _getch - читання клавіатури
#include <windows.h>  // консоль Windows, Beep, кольори

using namespace std;

// Скільки секунд у "хвилині" програми.
// Для тестування можна поставити 1, для справжньої роботи - 60.
const int SECONDS_PER_MINUTE = 60;

// Коди кольорів тексту в консолі Windows
const int COLOR_WHITE = 7;
const int COLOR_GREEN = 10;
const int COLOR_CYAN = 11;
const int COLOR_RED = 12;
const int COLOR_YELLOW = 14;

// ---------- ЕТАП 1: налаштування консолі ----------

void setupConsole() {
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);          // кодування введення
    SetConsoleOutputCP(1251);    // кодування виведення
    SetConsoleTitleA("Focus Timer");   // заголовок вікна консолі
}

// Переміщує курсор у позицію (x, y)
void moveCursor(int x, int y) {
    COORD position;
    position.X = (SHORT)x;
    position.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}

// Показує (true) або ховає (false) курсор
void setCursorVisible(bool visible) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = visible;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

// ---------- ЕТАП 7: кольори ----------

// Задає колір тексту, який виводитиметься далі
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Виводить заголовок екрана блакитним кольором
void printHeader(string title) {
    setColor(COLOR_CYAN);
    cout << "=== " << title << " ===" << endl;
    setColor(COLOR_WHITE);
}

// ---------- ЕТАП 2: дата і час ----------

tm getCurrentTime() {
    time_t now = time(nullptr);
    tm localTime;
    localtime_s(&localTime, &now);
    return localTime;
}

void printDate(tm t) {
    cout << setfill('0')
        << setw(2) << t.tm_mday << "."
        << setw(2) << t.tm_mon + 1 << "."
        << setw(4) << t.tm_year + 1900;
}

void printTime(tm t) {
    cout << setfill('0')
        << setw(2) << t.tm_hour << ":"
        << setw(2) << t.tm_min << ":"
        << setw(2) << t.tm_sec;
}

// Малює дату і час у рядках 2 і 3 екрана
void drawClock() {
    tm t = getCurrentTime();

    moveCursor(0, 2);
    cout << "Дата: ";
    printDate(t);

    moveCursor(0, 3);
    cout << "Час:  ";
    printTime(t);

    cout << setfill(' ');
}

// Виводить тривалість (у секундах) у форматі ГГ:ХХ:СС
void printDuration(int totalSeconds) {
    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int seconds = totalSeconds % 60;

    cout << setfill('0')
        << setw(2) << hours << ":"
        << setw(2) << minutes << ":"
        << setw(2) << seconds
        << setfill(' ');
}

// ---------- ЕТАП 3: головне меню ----------

void drawMenu() {
    system("cls");
    setColor(COLOR_CYAN);
    cout << "=========== FOCUS TIMER ===========" << endl;
    setColor(COLOR_WHITE);

    moveCursor(0, 5);
    cout << "ГОЛОВНЕ МЕНЮ" << endl << endl;
    cout << "1. Таймер фокусування" << endl;
    cout << "2. Режим Pomodoro" << endl;
    cout << "3. Секундомір" << endl;
    cout << "4. Вихід із програми" << endl << endl;
    cout << "Оберіть пункт меню (1-4): ";

    moveCursor(0, 14);
    cout << "Підказка: натисніть цифру; Esc - вихід із програми.";
}

// Чекає на вибір пункту меню, одночасно оновлюючи годинник.
// Повертає символ вибраного пункту ('1'-'4').
char waitForMenuChoice() {
    int lastSecond = -1;

    while (true) {
        tm t = getCurrentTime();

        if (t.tm_sec != lastSecond) {
            lastSecond = t.tm_sec;
            drawClock();
            moveCursor(26, 12);
        }

        if (_kbhit()) {
            char key = _getch();

            if (key >= '1' && key <= '4') {
                return key;
            }

            if (key == 27) {        // Esc - те саме, що пункт 4
                return '4';
            }

            // Неправильна клавіша - показуємо повідомлення червоним
            moveCursor(0, 16);
            setColor(COLOR_RED);
            cout << "Помилка: оберіть число від 1 до 4!   ";
            setColor(COLOR_WHITE);
            moveCursor(26, 12);
        }

        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

// ---------- ЕТАП 4: спільні функції для таймерів ----------

// Якщо allowEmpty = true, порожній рядок (просто Enter) вважається нулем.
int readNumber(string prompt, int minValue, int maxValue, bool allowEmpty = false) {
    while (true) {
        cout << prompt;
        string text;

        // Якщо введення "зламалось" (наприклад, Ctrl+Z) - відновлюємо його
        if (!getline(cin, text)) {
            cin.clear();
            text = "";
        }

        if (allowEmpty && text.empty()) {
            return 0;
        }

        bool correct = !text.empty() && text.length() <= 4;
        for (size_t i = 0; i < text.length(); i++) {
            if (text[i] < '0' || text[i] > '9') {
                correct = false;
            }
        }

        if (correct) {
            int value = stoi(text);
            if (value >= minValue && value <= maxValue) {
                return value;
            }
        }

        setColor(COLOR_RED);
        cout << "Помилка! Введіть ціле число від "
            << minValue << " до " << maxValue << "." << endl;
        setColor(COLOR_WHITE);
    }
}

// Очищає буфер клавіатури
void clearKeyboardBuffer() {
    while (_kbhit()) {
        _getch();
    }
}

// ---------- ЕТАП 7: смуга прогресу ----------

// Малює смугу прогресу виду
void drawProgressBar(int percent) {
    const int WIDTH = 30;                   // довжина смуги в символах
    int filled = percent * WIDTH / 100;     // скільки символів заповнено

    cout << "[";
    for (int i = 0; i < WIDTH; i++) {
        if (i < filled) {
            cout << "#";
        }
        else {
            cout << ".";
        }
    }
    cout << "] " << setw(3) << percent << "%";
}

// Виконує відлік заданої кількості мілісекунд.
// "row" - рядок екрана, у якому показується залишок часу
// (стан - у наступному рядку, смуга прогресу - ще нижче).
// Керування: пробіл - пауза/продовження, Esc - зупинка.
// Повертає true, якщо час закінчився сам; false, якщо натиснуто Esc.
bool countdown(long long totalMs, int row) {
    bool running = true;            // true - йде відлік, false - пауза
    long long accumulatedMs = 0;    // скільки мс вже відпрацював таймер
    auto lastStart = chrono::steady_clock::now();  // момент останнього старту

    int lastSecond = -1;            // остання секунда годинника
    int lastRemaining = -1;         // останній показаний залишок
    bool lastRunning = !running;    // останній показаний стан

    while (true) {
        // Оновлюємо годинник, коли змінилась секунда
        tm t = getCurrentTime();
        if (t.tm_sec != lastSecond) {
            lastSecond = t.tm_sec;
            drawClock();
        }

        // Рахуємо, скільки часу минуло насправді
        long long elapsedMs = accumulatedMs;
        if (running) {
            auto now = chrono::steady_clock::now();
            elapsedMs += chrono::duration_cast<chrono::milliseconds>(
                now - lastStart).count();
        }

        long long remainingMs = totalMs - elapsedMs;
        if (remainingMs < 0) {
            remainingMs = 0;
        }

        // Округлення вгору: 0.4 с показуємо як 00:00:01
        int remainingSeconds = (int)((remainingMs + 999) / 1000);

        // Перемальовуємо лише коли щось змінилось
        if (remainingSeconds != lastRemaining || running != lastRunning) {
            lastRemaining = remainingSeconds;
            lastRunning = running;

            // Відсоток виконання (від 0 до 100)
            int percent = (int)(elapsedMs * 100 / totalMs);
            if (percent > 100) {
                percent = 100;
            }

            // Зелений колір - відлік іде, жовтий - пауза
            if (running) {
                setColor(COLOR_GREEN);
            }
            else {
                setColor(COLOR_YELLOW);
            }

            moveCursor(0, row);
            cout << "Залишилось: ";
            printDuration(remainingSeconds);

            moveCursor(0, row + 1);
            if (running) {
                cout << "Стан: йде відлік   ";
            }
            else {
                cout << "Стан: ПАУЗА        ";
            }

            moveCursor(0, row + 2);
            drawProgressBar(percent);

            setColor(COLOR_WHITE);
        }

        // Час вийшов - повідомляємо, що відлік завершено
        if (remainingMs == 0) {
            return true;
        }

        // Обробка клавіш
        if (_kbhit()) {
            char key = _getch();

            if (key == ' ') {
                auto now = chrono::steady_clock::now();
                if (running) {
                    // Пауза: запам'ятовуємо, скільки вже відпрацювали
                    accumulatedMs += chrono::duration_cast<chrono::milliseconds>(
                        now - lastStart).count();
                    running = false;
                }
                else {
                    // Продовження: починаємо відлік моменту заново
                    lastStart = now;
                    running = true;
                }
            }
            else if (key == 27) {   // 27 - код клавіші Esc
                return false;
            }
        }

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

// ---------- ЕТАП 5: таймер фокусування ----------

void runFocusTimer() {
    // --- 1. Введення тривалості ---
    system("cls");
    setCursorVisible(true);
    printHeader("ТАЙМЕР ФОКУСУВАННЯ");
    cout << endl;

    int hours = 0;
    int minutes = 0;

    cout << "Можна вводити лише години, лише хвилини або обидва значення." << endl;
    cout << "Щоб пропустити поле, просто натисніть Enter." << endl << endl;

    while (hours == 0 && minutes == 0) {
        hours = readNumber("Години (0-23): ", 0, 23, true);
        minutes = readNumber("Хвилини (0-1439): ", 0, 1439, true);

        if (hours == 0 && minutes == 0) {
            setColor(COLOR_RED);
            cout << "Тривалість має бути більшою за нуль!" << endl << endl;
            setColor(COLOR_WHITE);
        }
    }

    setCursorVisible(false);

    long long totalMs = (hours * 3600LL + minutes * 60LL) * 1000LL;

    // --- 2. Малюємо статичну частину екрана ---
    system("cls");
    printHeader("ТАЙМЕР ФОКУСУВАННЯ");
    moveCursor(0, 10);
    cout << "Пробіл - пауза / продовження" << endl;
    cout << "Esc    - зупинити і повернутися в меню" << endl;

    // --- 3. Відлік ---
    bool finished = countdown(totalMs, 5);

    // --- 4. Завершення ---
    moveCursor(0, 13);

    if (finished) {
        setColor(COLOR_GREEN);
        cout << "*** ЧАС ВИЙШОВ! Сесію фокусування завершено. ***" << endl;
        cout << "Чудова робота! Зробіть перерву." << endl;
        setColor(COLOR_WHITE);
        Beep(800, 300);
        Beep(1000, 300);
        Beep(1200, 500);
    }
    else {
        cout << "Таймер зупинено." << endl;
    }

    cout << endl << "Натисніть будь-яку клавішу для повернення в меню...";
    clearKeyboardBuffer();
    _getch();
}

// ---------- ЕТАП 5: режим Pomodoro ----------

const int SESSION_COUNT = 8;    // всього сесій у циклі

// Тривалість кожної сесії у хвилинах
int sessionMinutes[SESSION_COUNT] = { 25, 5, 25, 5, 25, 5, 25, 15 };

// Назва кожної сесії
string sessionNames[SESSION_COUNT] = {
    "Фокус-сесія",
    "Коротка перерва",
    "Фокус-сесія",
    "Коротка перерва",
    "Фокус-сесія",
    "Коротка перерва",
    "Фокус-сесія",
    "Довга перерва"
};

void runPomodoro() {
    system("cls");
    setCursorVisible(false);
    printHeader("РЕЖИМ POMODORO");

    moveCursor(0, 13);
    cout << "Пробіл - пауза / продовження" << endl;
    cout << "Esc    - зупинити цикл і повернутися в меню" << endl;

    bool allDone = true;    // true, якщо весь цикл пройдено до кінця

    for (int i = 0; i < SESSION_COUNT; i++) {
        // Показуємо номер і тип поточної сесії
        moveCursor(0, 5);
        cout << "Сесія " << i + 1 << " з " << SESSION_COUNT << "          ";

        moveCursor(0, 6);
        cout << "Тип: ";
        // Фокус-сесія - блакитним, перерва - жовтим
        if (i % 2 == 0 && i < SESSION_COUNT - 1) {
            setColor(COLOR_CYAN);
        }
        else {
            setColor(COLOR_YELLOW);
        }
        cout << sessionNames[i] << "                    ";
        setColor(COLOR_WHITE);

        long long totalMs = sessionMinutes[i] * SECONDS_PER_MINUTE * 1000LL;

        bool finished = countdown(totalMs, 8);

        if (!finished) {
            allDone = false;    // користувач натиснув Esc
            break;              // виходимо з циклу for
        }

        // Сесію завершено - сигнал і повідомлення про наступну
        Beep(1000, 400);
        if (i < SESSION_COUNT - 1) {
            moveCursor(0, 16);
            cout << "Завершено: " << sessionNames[i]
                << ". Далі: " << sessionNames[i + 1] << ".          ";
        }
    }

    moveCursor(0, 18);
    if (allDone) {
        setColor(COLOR_GREEN);
        cout << "*** ЦИКЛ POMODORO ЗАВЕРШЕНО! Чудова робота! ***" << endl;
        setColor(COLOR_WHITE);
        Beep(800, 300);
        Beep(1000, 300);
        Beep(1200, 500);
    }
    else {
        cout << "Цикл Pomodoro зупинено." << endl;
    }

    cout << endl << "Натисніть будь-яку клавішу для повернення в меню...";
    clearKeyboardBuffer();
    _getch();
}

// ---------- ЕТАП 6: секундомір ----------

void runStopwatch() {
    system("cls");
    setCursorVisible(false);
    printHeader("СЕКУНДОМІР");

    moveCursor(0, 9);
    cout << "Пробіл - старт / пауза / продовження" << endl;
    cout << "Enter  - скинути на нуль" << endl;
    cout << "Esc    - повернутися в меню" << endl;

    bool running = false;           // true - секундомір іде
    bool hasStarted = false;        // true - його вже запускали (після скидання - false)
    long long accumulatedMs = 0;    // скільки мс набігло до останньої паузи
    auto lastStart = chrono::steady_clock::now();   // момент останнього старту

    int lastSecond = -1;            // остання секунда годинника
    int lastShown = -1;             // останній показаний результат (у секундах)
    int lastState = -1;             // останній показаний стан

    bool exitRequested = false;     // true - користувач натиснув Esc

    while (!exitRequested) {
        // Оновлюємо годинник, коли змінилась секунда
        tm t = getCurrentTime();
        if (t.tm_sec != lastSecond) {
            lastSecond = t.tm_sec;
            drawClock();
        }

        // Рахуємо, скільки часу набігло насправді
        long long elapsedMs = accumulatedMs;
        if (running) {
            auto now = chrono::steady_clock::now();
            elapsedMs += chrono::duration_cast<chrono::milliseconds>(
                now - lastStart).count();
        }

        int shownSeconds = (int)(elapsedMs / 1000);     // ціла кількість секунд

        // Стан: 0 - готовий, 1 - іде, 2 - пауза
        int state;
        if (running) {
            state = 1;
        }
        else if (hasStarted) {
            state = 2;
        }
        else {
            state = 0;
        }

        // Перемальовуємо лише коли щось змінилось
        if (shownSeconds != lastShown || state != lastState) {
            lastShown = shownSeconds;
            lastState = state;

            // Зелений - іде, жовтий - пауза, білий - готовий
            if (state == 1) {
                setColor(COLOR_GREEN);
            }
            else if (state == 2) {
                setColor(COLOR_YELLOW);
            }
            else {
                setColor(COLOR_WHITE);
            }

            moveCursor(0, 5);
            cout << "Пройшло: ";
            printDuration(shownSeconds);

            moveCursor(0, 6);
            if (state == 1) {
                cout << "Стан: іде               ";
            }
            else if (state == 2) {
                cout << "Стан: ПАУЗА             ";
            }
            else {
                cout << "Стан: готовий до старту ";
            }

            setColor(COLOR_WHITE);
        }

        // Обробка клавіш
        if (_kbhit()) {
            char key = _getch();

            if (key == ' ') {
                auto now = chrono::steady_clock::now();
                if (running) {
                    // Пауза: зберігаємо накопичений час
                    accumulatedMs += chrono::duration_cast<chrono::milliseconds>(
                        now - lastStart).count();
                    running = false;
                }
                else {
                    // Старт або продовження
                    lastStart = now;
                    running = true;
                    hasStarted = true;
                }
            }
            else if (key == 13) {   // 13 - код клавіші Enter
                // Скидання: все обнуляємо
                accumulatedMs = 0;
                running = false;
                hasStarted = false;
            }
            else if (key == 27) {   // 27 - код клавіші Esc
                exitRequested = true;
            }
        }

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

// ---------- Головна функція ----------

int main() {
    setupConsole();
    setCursorVisible(false);

    bool running = true;

    while (running) {
        drawMenu();
        char choice = waitForMenuChoice();

        switch (choice) {
        case '1':
            runFocusTimer();
            break;
        case '2':
            runPomodoro();
            break;
        case '3':
            runStopwatch();
            break;
        case '4':
            running = false;
            break;
        }
    }

    system("cls");
    setColor(COLOR_WHITE);
    setCursorVisible(true);
    cout << "Дякуємо за користування програмою. До побачення!" << endl;
    return 0;
}