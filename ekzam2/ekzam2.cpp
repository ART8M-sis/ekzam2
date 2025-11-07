// ekzam2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

// ekzam2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <Windows.h>

using namespace std;

class FinancialItem {
protected:
    string name;      // Назва об'єкту (гаманець, карта тощо)
    double balance;   // Поточний баланс
    string id;        // Унікальний ідентифікатор

public:
    FinancialItem(const string& itemName, const string& itemId) : name(itemName), balance(0.0), id(itemId) {}

    virtual ~FinancialItem() = default;

    virtual void deposit(double amount) {// Поповнення рахунку 
        if (amount > 0) {
            balance += amount;
            cout << "Поповнено " << name << " на " << amount << " грн. Новий баланс: " << balance << " грн.\n";
        }
        else {
            cout << "Помилка: сума поповнення має бути додатньою!\n";
        }
    }

    virtual bool withdraw(double amount) {// Зняття коштів
        if (amount <= 0) {
            cout << "Помилка: сума зняття має бути додатньою!\n";
            return false;
        }
        if (amount <= balance) {
            balance -= amount;
            cout << "Знято з " << name << " " << amount << " грн. Залишок: " << balance << " грн.\n";
            return true;
        }
        cout << "Помилка: недостатньо коштів на " << name << "\n";
        return false;
    }

    string getName() const { return name; }
    double getBalance() const { return balance; }
    string getId() const { return id; }
    virtual string getType() const = 0;
};

//Гаманець
class Wallet : public FinancialItem {
public:
    Wallet(const string& walletName, const string& walletId) : FinancialItem(walletName, walletId) {}

    string getType() const override {
        return "Wallet";
    }
};

//Карти
class Card : public FinancialItem {// Базовий клас для карт 
protected:
    string cardNumber;  // Номер картки
    string expiryDate;  // Термін дії

public:
    Card(const string& cardName, const string& cardId, const string& number, const string& expiry)
        : FinancialItem(cardName, cardId), cardNumber(number), expiryDate(expiry) {
    }
    string getCardNumber() const { return cardNumber; }
    string getExpiryDate() const { return expiryDate; }
};

//Дебітова
class DebitCard : public Card {
public:
    DebitCard(const string& cardName, const string& cardId, const string& number, const string& expiry)
        : Card(cardName, cardId, number, expiry) {
    }
    string getType() const override {
        return "Debit Card";
    }
};

//Кредитна
class CreditCard : public Card {
private:
    double creditLimit;    //Кредитний ліміт
    double availableCredit; // Доступний залишок

public:
    CreditCard(const string& cardName, const string& cardId, const string& number, const string& expiry, double limit)
        : Card(cardName, cardId, number, expiry), creditLimit(limit), availableCredit(limit) {
    }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "Помилка: сума зняття має бути додатньою!\n";
            return false;
        }
        if (amount <= balance) {
            balance -= amount;
            cout << "Знято з " << name << " " << amount << " грн. Залишок: " << balance << " грн.\n";
            return true;
        }
        else if (amount <= balance + availableCredit) {
            double creditUsed = amount - balance;  // Сума, взята в кредит
            balance = 0;  // Власні кошти обнуляються
            availableCredit -= creditUsed;  // Зменшуємо доступний кредит
            cout << "Знято з " << name << " " << amount << " грн. ";
            cout << "Використано кредитних коштів: " << creditUsed << " грн. ";
            cout << "Доступний кредит: " << availableCredit << " грн.\n";
            return true;
        }
        cout << "Помилка: недостатньо коштів на " << name << "\n";
        return false;
    }

    string getType() const override {
        return "Credit Card";
    }

    double getCreditLimit() const { return creditLimit; }
    double getAvailableCredit() const { return availableCredit; }
};

//Витрати
struct Expense {
    string id;                    // ID витрати
    double amount;                // Сума витрати
    string category;              // Категорія (їжа, транспорт ...)
    string date;                  // Дата витрати
    string financialItemId;       // ID об'єкту
    string description;           // Опис витрати
};

// Система керування витратами
class FinanceManager {
private:
    vector<FinancialItem*> FinancialItems; // Всі фінансові об'єкти
    vector<Expense> expenses;      // Всі витрати
    vector<string> categories;     // Всі категорії витрат
    int nextExpenseId;             // ID витрат

    // Генерація ID для об'єктів
    string generateId(const string& prefix) {
        return prefix + to_string(rand() % 10000 + 1);
    }

    // Отримання поточної дати
    string getCurrentDate() {
        return "2024-01-01"; // Заглушка
    }

    FinancialItem* findFinancialItemById(const string& id) {
        for (size_t i = 0; i < FinancialItems.size(); i++) {
            if (FinancialItems[i]->getId() == id) {
                return FinancialItems[i];
            }
        }
        return nullptr;
    }

    // Допоміжна функція для валідації вводу
    double getValidatedAmount() {
        double amount;
        while (!(cin >> amount) || amount <= 0) {
            cout << "Некоректна сума. Спробуйте ще раз: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        return amount;
    }

public:
    FinanceManager() : nextExpenseId(1) {
        categories = { "Їжа", "Транспорт", "Розваги", "Одяг", "Комунальні послуги" };
    }

    ~FinanceManager() {
        // Очищення пам'яті
        for (auto item : FinancialItems) {
            delete item;
        }
    }

    void showMainMenu() {
        while (true) {
            cout << "\n   СИСТЕМА УПРАВЛІННЯ ФІНАНСАМИ   \n";
            cout << "1. Додати фінансовий об'єкт\n";
            cout << "2. Переглянути всі об'єкти\n";
            cout << "3. Поповнити рахунок\n";
            cout << "4. Зняти кошти\n";
            cout << "5. Додати витрату\n";
            cout << "6. Переглянути витрати\n";
            cout << "0. Вихід\n";
            cout << "Оберіть опцію: ";

            int choice;
            cin >> choice;

            switch (choice) {
            case 1: addInstrumentMenu(); break;
            case 2: showAllItems(); break;
            case 3: depositToItem(); break;
            case 4: withdrawFromItem(); break;
            case 5: addExpense(); break;
            case 6: showExpenses(); break;
            case 0: return;
            default:
                cout << "Невірний вибір. Спробуйте ще раз.\n";
            }
        }
    }

    void addInstrumentMenu() {
        while (true) {
            cout << "\n   ДОДАВАННЯ ФІНАНСОВОГО ОБ'ЄКТА   \n";
            cout << "1. Гаманець\n";
            cout << "2. Дебетова карта\n";
            cout << "3. Кредитна карта\n";
            cout << "0. Назад\n";
            cout << "Оберіть тип: ";

            int choice;
            cin >> choice;

            if (choice == 0) return;

            string name;
            cout << "Введіть назву: ";
            getline(cin, name);

            switch (choice) {
            case 1:
                addWallet(name);
                return;
            case 2: {
                string cardNumber, expiryDate;
                cout << "Введіть номер картки: ";
                getline(cin, cardNumber);
                cout << "Введіть термін дії (мм/рр): ";
                getline(cin, expiryDate);
                addDebitCard(name, cardNumber, expiryDate);
                return;
            }
            case 3: {
                string cardNumber, expiryDate;
                double creditLimit;
                cout << "Введіть номер картки: ";
                getline(cin, cardNumber);
                cout << "Введіть термін дії (мм/рр): ";
                getline(cin, expiryDate);
                cout << "Введіть кредитний ліміт: ";
                creditLimit = getValidatedAmount();
                addCreditCard(name, cardNumber, expiryDate, creditLimit);
                return;
            }
            default:
                cout << "Невірний вибір.\n";
            }
        }
    }



    void addWallet(const string& name) {
        string id = generateId("W");
        FinancialItems.push_back(new Wallet(name, id));
        cout << "Гаманець '" << name << "' успішно додано! ID: " << id << "\n";
    }

    void addDebitCard(const string& name, const string& cardNumber, const string& expiryDate) {
        string id = generateId("D");
        FinancialItems.push_back(new DebitCard(name, id, cardNumber, expiryDate));
        cout << "Дебетову карту '" << name << "' успішно додано! ID: " << id << "\n";
    }

    void addCreditCard(const string& name, const string& cardNumber, const string& expiryDate, double creditLimit) {
        string id = generateId("C");
        FinancialItems.push_back(new CreditCard(name, id, cardNumber, expiryDate, creditLimit));
        cout << "Кредитну карту '" << name << "' успішно додано! ID: " << id << "\n";
    }

    void addExpense() {
        if (FinancialItems.empty()) {
            cout << "Спочатку додайте фінансовий об'єкт!\n";
            return;
        }

        Expense expense;
        expense.id = "E" + to_string(nextExpenseId++);

        cout << "Введіть суму витрати: ";
        expense.amount = getValidatedAmount();
        cin.ignore();

        cout << "Введіть опис витрати: ";
        getline(cin, expense.description);

        // Вибір категорії
        cout << "Доступні категорії:\n";
        for (size_t i = 0; i < categories.size(); i++) {
            cout << i + 1 << ". " << categories[i] << "\n";
        }
        cout << "Оберіть категорію (1-" << categories.size() << "): ";

        int categoryChoice;
        cin >> categoryChoice;
        if (categoryChoice > 0 && categoryChoice <= categories.size()) {
            expense.category = categories[categoryChoice - 1];
        }
        else {
            expense.category = "Інше";
        }

        // Вибір фінансового об'єкта
        cout << "Доступні фінансові об'єкти:\n";
        showAllItems();
        cout << "Введіть ID об'єкта: ";
        cin >> expense.financialItemId;

        expense.date = getCurrentDate();

        FinancialItem* item = findFinancialItemById(expense.financialItemId);
        if (item && item->withdraw(expense.amount)) {
            expenses.push_back(expense);
            cout << "Витрату успішно додано!\n";
        }
        else {
            cout << "Помилка при додаванні витрати. Перевірте ID та доступні кошти.\n";
        }
    }



    void showAllItems() {
        if (FinancialItems.empty()) {
            cout << "Фінансові об'єкти відсутні.\n";
            return;
        }

        cout << "\n   ФІНАНСОВІ ОБ'ЄКТИ   \n";
        for (size_t i = 0; i < FinancialItems.size(); i++) {
            cout << i + 1 << ". Тип: " << FinancialItems[i]->getType()
                << " | Назва: " << FinancialItems[i]->getName()
                << " | Баланс: " << FinancialItems[i]->getBalance() << " грн"
                << " | ID: " << FinancialItems[i]->getId();

            // Додаткова інформація для кредитних карт
            if (CreditCard* creditCard = dynamic_cast<CreditCard*>(FinancialItems[i])) {
                cout << " | Кредитний ліміт: " << creditCard->getCreditLimit()
                    << " | Доступний кредит: " << creditCard->getAvailableCredit();
            }
            cout << "\n";
        }
    }

    void showExpenses() {
        if (expenses.empty()) {
            cout << "Витрати відсутні.\n";
            return;
        }

        cout << "\n   ВСІ ВИТРАТИ   \n";
        for (size_t i = 0; i < expenses.size(); i++) {
            cout << i + 1 << ". ID: " << expenses[i].id
                << " | Дата: " << expenses[i].date
                << " | Сума: " << expenses[i].amount << " грн"
                << " | Категорія: " << expenses[i].category
                << " | Опис: " << expenses[i].description
                << " | ID об'єкта: " << expenses[i].financialItemId << "\n";
        }
    }



    void depositToItem() {
        if (FinancialItems.empty()) {
            cout << "Фінансові об'єкти відсутні!\n";
            return;
        }

        string id;
        cout << "Введіть ID об'єкта: ";
        cin >> id;

        FinancialItem* item = findFinancialItemById(id);
        if (item) {
            cout << "Введіть суму для поповнення: ";
            double amount = getValidatedAmount();
            item->deposit(amount);
        }
        else {
            cout << "Об'єкт з ID " << id << " не знайдено.\n";
        }
    }

    void withdrawFromItem() {
        if (FinancialItems.empty()) {
            cout << "Фінансові об'єкти відсутні!\n";
            return;
        }

        string id;
        cout << "Введіть ID об'єкта: ";
        cin >> id;

        FinancialItem* item = findFinancialItemById(id);
        if (item) {
            cout << "Введіть суму для зняття: ";
            double amount = getValidatedAmount();
            item->withdraw(amount);
        }
        else {
            cout << "Об'єкт з ID " << id << " не знайдено.\n";
        }
    }
};




int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    srand(static_cast<unsigned int>(time(nullptr)));

    FinanceManager manager;
    cout << "Ласкаво просимо до системи управління персональними фінансами!\n";
    manager.showMainMenu();

    cout << "Дякуємо за використання програми!\n";

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
