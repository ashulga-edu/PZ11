#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <cstdlib>
#include <io.h>
#include <fcntl.h>

struct AppError {
    std::wstring message;
    AppError(const std::wstring& m) : message(m) {}
};

struct Operation {
    int id;
    std::wstring type;
    std::wstring details;
};

enum class MenuItem {
    ComputeAreas = 1,
    ComputeSums,
    ShowIds,
    ShowById,
    Help,
    Exit
};

void ClearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void WaitEnter() {
    std::wcout << L"\nНатисніть Enter для продовження...";
    std::wstring tmp;
    std::getline(std::wcin, tmp);
}

int ReadInt(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring line;
    if (!std::getline(std::wcin, line)) {
        throw AppError(L"Помилка читання введення.");
    }

    std::wstringstream ss(line);
    int value;
    if (!(ss >> value)) {
        throw AppError(L"Некоректне ціле число. Спробуйте ще раз.");
    }

    ss >> std::ws;
    if (!ss.eof()) {
        throw AppError(L"У рядку є зайві символи. Вводьте лише одне ціле число.");
    }

    return value;
}

double ReadDouble(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring line;
    if (!std::getline(std::wcin, line)) {
        throw AppError(L"Помилка читання введення.");
    }

    std::wstringstream ss(line);
    double value;
    if (!(ss >> value)) {
        throw AppError(L"Некоректне дійсне число. Спробуйте ще раз.");
    }

    ss >> std::ws;
    if (!ss.eof()) {
        throw AppError(L"У рядку є зайві символи. Вводьте лише одне число.");
    }

    return value;
}

int ReadPositiveInt(const std::wstring& prompt) {
    int value = ReadInt(prompt);
    if (value <= 0) {
        throw AppError(L"Значення має бути додатним.");
    }
    return value;
}

double ReadPositiveDouble(const std::wstring& prompt) {
    double value = ReadDouble(prompt);
    if (value <= 0.0) {
        throw AppError(L"Значення має бути додатним.");
    }
    return value;
}

MenuItem ReadMenuChoice() {
    int choice = ReadInt(L"Ваш вибір: ");
    if (choice < static_cast<int>(MenuItem::ComputeAreas) ||
        choice > static_cast<int>(MenuItem::Exit)) {
        throw AppError(L"Невірний пункт меню. Оберіть число від 1 до 6.");
    }
    return static_cast<MenuItem>(choice);
}

double area(int side) {
    if (side <= 0) {
        throw AppError(L"Довжина боку квадрата має бути додатною.");
    }
    return static_cast<double>(side) * static_cast<double>(side);
}

double area(double side) {
    if (side <= 0.0) {
        throw AppError(L"Довжина боку квадрата має бути додатною.");
    }
    return side * side;
}

double area(double width, double height) {
    if (width <= 0.0 || height <= 0.0) {
        throw AppError(L"Сторони прямокутника мають бути додатними.");
    }
    return width * height;
}

int sum(int a, int b) {
    return a + b;
}

int sum(int a, int b, int c) {
    return a + b + c;
}

double sum(double x, double y) {
    return x + y;
}

void RunTask1(std::vector<Operation>& history, int& nextId) {
    std::wcout << L"=== Обчислення площі фігур (перевантаження area) ===" << std::endl;

    int sideInt = ReadPositiveInt(L"Введіть цілий бік квадрата (>0): ");
    double areaInt = area(sideInt);

    double sideDouble = ReadPositiveDouble(L"Введіть дійсний бік квадрата (>0): ");
    double areaDouble = area(sideDouble);

    double width = ReadPositiveDouble(L"Введіть ширину прямокутника (>0): ");
    double height = ReadPositiveDouble(L"Введіть висоту прямокутника (>0): ");
    double areaRect = area(width, height);

    std::wcout << L"\nПлоща квадрата з цілим боком (area(int)): " << areaInt << std::endl;
    std::wcout << L"Площа квадрата з дійсним боком (area(double)): " << areaDouble << std::endl;
    std::wcout << L"Площа прямокутника (area(double,double)): " << areaRect << std::endl;

    std::wostringstream oss;
    oss << L"Обчислення площ: square(int side=" << sideInt << L", area=" << areaInt
        << L"); square(double side=" << sideDouble << L", area=" << areaDouble
        << L"); rectangle(width=" << width << L", height=" << height
        << L", area=" << areaRect << L")";

    Operation op;
    op.id = nextId++;
    op.type = L"Площі фігур";
    op.details = oss.str();
    history.push_back(op);
}

void RunTask2(std::vector<Operation>& history, int& nextId) {
    std::wcout << L"=== Обчислення сум (перевантаження sum) ===" << std::endl;

    int a = ReadInt(L"Введіть перше ціле число a: ");
    int b = ReadInt(L"Введіть друге ціле число b: ");
    int c = ReadInt(L"Введіть третє ціле число c: ");

    int s2 = sum(a, b);
    int s3 = sum(a, b, c);

    double x = ReadDouble(L"Введіть дійсне число x: ");
    double y = ReadDouble(L"Введіть дійсне число y: ");
    double sDouble = sum(x, y);

    std::wcout << L"\nСума двох цілих чисел (sum(int,int)): " << s2 << std::endl;
    std::wcout << L"Сума трьох цілих чисел (sum(int,int,int)): " << s3 << std::endl;
    std::wcout << L"Сума двох дійсних чисел (sum(double,double)): " << sDouble << std::endl;

    std::wostringstream oss;
    oss << L"Обчислення сум: ints a=" << a << L", b=" << b << L", c=" << c
        << L", sum(a,b)=" << s2 << L", sum(a,b,c)=" << s3
        << L"; doubles x=" << x << L", y=" << y << L", sum(x,y)=" << sDouble;

    Operation op;
    op.id = nextId++;
    op.type = L"Суми чисел";
    op.details = oss.str();
    history.push_back(op);
}

void ShowOperationIds(const std::vector<Operation>& history) {
    if (history.empty()) {
        throw AppError(L"Історія операцій порожня. Спочатку виконайте хоча б одну операцію.");
    }
    std::wcout << L"Список ID виконаних операцій:" << std::endl;
    for (const auto& op : history) {
        std::wcout << L"ID: " << op.id << L", тип: " << op.type << std::endl;
    }
}

void ShowOperationById(const std::vector<Operation>& history) {
    if (history.empty()) {
        throw AppError(L"Історія операцій порожня. Спочатку виконайте хоча б одну операцію.");
    }

    int id = ReadInt(L"Введіть ID операції: ");
    for (const auto& op : history) {
        if (op.id == id) {
            std::wcout << L"\nID: " << op.id << std::endl;
            std::wcout << L"Тип: " << op.type << std::endl;
            std::wcout << L"Деталі: " << op.details << std::endl;
            return;
        }
    }

    throw AppError(L"Операцію з таким ID не знайдено.");
}

void ShowHelp() {
    std::wcout << L"Програма демонструє моє представлення перевантаження функцій у C++." << std::endl;
    std::wcout << L"Пункт 1: обчислення площі квадрата та прямокутника "
        L"(функції area(int), area(double), area(double,double))." << std::endl;
    std::wcout << L"Пункт 2: обчислення сум цілих і дійсних чисел "
        L"(функції sum(int,int), sum(int,int,int), sum(double,double))." << std::endl;
    std::wcout << L"Кожне виконання зберігається як операція з унікальним ID, "
        L"яку можна переглянути пізніше." << std::endl;
}

void PrintMenu() {
    std::wcout << L"=============================" << std::endl;
    std::wcout << L"1. Завдання 1: Обчислення площі квадрата і прямокутника" << std::endl;
    std::wcout << L"2. Завдання 2: Обчислення суми чисел" << std::endl;
    std::wcout << L"3. Показати ID усіх операцій" << std::endl;
    std::wcout << L"4. Показати операцію за ID" << std::endl;
    std::wcout << L"5. Довідка" << std::endl;
    std::wcout << L"6. Вихід" << std::endl;
    std::wcout << L"=============================" << std::endl;
}

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif

    std::vector<Operation> history;
    int nextId = 1;
    bool running = true;

    ClearScreen();

    while (running) {
        try {
            PrintMenu();
            MenuItem choice = ReadMenuChoice();
            ClearScreen();

            switch (choice) {
            case MenuItem::ComputeAreas:
                RunTask1(history, nextId);
                break;
            case MenuItem::ComputeSums:
                RunTask2(history, nextId);
                break;
            case MenuItem::ShowIds:
                ShowOperationIds(history);
                break;
            case MenuItem::ShowById:
                ShowOperationById(history);
                break;
            case MenuItem::Help:
                ShowHelp();
                break;
            case MenuItem::Exit:
                running = false;
                continue;
            }

            WaitEnter();
            ClearScreen();
        }
        catch (const AppError& e) {
            std::wcout << L"\nПомилка: " << e.message << std::endl;
            WaitEnter();
            ClearScreen();
        }
        catch (...) {
            std::wcout << L"\nНевідома помилка." << std::endl;
            WaitEnter();
            ClearScreen();
        }
    }

    return 0;
}
