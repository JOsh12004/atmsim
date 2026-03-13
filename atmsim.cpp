#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <conio.h>
#include <vector>

using namespace std;

struct Account {
    string name;
    string birthday;
    string contactNumber;
    string accountNumber;
    int    balance;
    string encryptedPassword;
};

class FileManager {
public:
    static const string MAIN_FILE;
    static const string CARD_FILE;

    static void loadAccounts(vector<Account>& accounts) {
        ifstream file(MAIN_FILE);
        if (!file.is_open()) return;

        Account acc;
        string line;

        while (getline(file, line)) {
            if (line.find("Name: ")           != string::npos) acc.name            = line.substr(6);
            else if (line.find("Birthday: ")  != string::npos) acc.birthday        = line.substr(10);
            else if (line.find("Contact Number: ") != string::npos) acc.contactNumber = line.substr(16);
            else if (line.find("Account Number: ") != string::npos) acc.accountNumber  = line.substr(16);
            else if (line.find("Balance: ")   != string::npos) acc.balance         = stoi(line.substr(9));
            else if (line.find("Encrypted Password: ") != string::npos) {
                acc.encryptedPassword = line.substr(20);
                accounts.push_back(acc);
                acc = Account{};
            }
        }
        file.close();
    }


    static void saveAccounts(const vector<Account>& accounts) {
        ofstream file(MAIN_FILE, ios::trunc);
        if (!file.is_open()) {
            cout << "ERROR: Could not save account data.\n";
            return;
        }
        for (const auto& acc : accounts) {
            file << "Name: "               << acc.name               << "\n";
            file << "Birthday: "           << acc.birthday           << "\n";
            file << "Contact Number: "     << acc.contactNumber      << "\n";
            file << "Account Number: "     << acc.accountNumber      << "\n";
            file << "Balance: "            << acc.balance            << "\n";
            file << "Encrypted Password: " << acc.encryptedPassword  << "\n";
            file << "------------------------\n";
        }
        file.close();
    }


    static void appendToCard(const Account& acc, const string& encryptedPass) {
        ofstream cardFile(CARD_FILE, ios::app);
        if (cardFile.is_open()) {
            cardFile << "Account Number: "     << acc.accountNumber << "\n";
            cardFile << "Encrypted Password: " << encryptedPass     << "\n";
            cardFile << "------------------------\n";
            cardFile.close();
        }
    }


    static bool cardInserted() {
        ifstream f(CARD_FILE);
        return f.is_open();
    }


    static string readPassFromCard(const string& accountNumber) {
        ifstream file(CARD_FILE);
        string line, result;
        if (!file.is_open()) return result;

        while (getline(file, line)) {
            if (line.find("Account Number: " + accountNumber) != string::npos) {
                getline(file, line);
                result = line.substr(line.find(":") + 2);
                break;
            }
        }
        file.close();
        return result;
    }
};

const string FileManager::MAIN_FILE = "registration_info.txt";
const string FileManager::CARD_FILE = "D:\\card_info.txt";



class Bank {
private:
    vector<Account> accounts;
    int loggedInIndex;

    string PassWOrd();
    string EnPass(const string& password);
    string DePass(const string& enpassword);
    string GenAccNum();

public:
    Bank();

    int  menu1();
    int  menu2();
    void registerA();
    bool logIn();
    void displayBalance();
    void withdraw();
    bool isWithdrawalAllowed(int amount);
    void transferFunds();
    void Deposit();
    void changePin();


    int  getNumAccounts() const { return (int)accounts.size(); }
};


Bank::Bank() : loggedInIndex(-1) {
    FileManager::loadAccounts(accounts);
    cout << "[INFO] Loaded " << accounts.size() << " account(s) from file.\n";
}


string Bank::PassWOrd() {
    char password[7];
    char ch;
    int i = 0;

    cout << "\nENTER PINCODE: ";
    while (true) {
        ch = _getch();
        if (ch == 13) { password[i] = '\0'; break; }
        else if (ch == 8 && i > 0) { cout << "\b \b"; i--; }
        else if (i < 6) { password[i++] = ch; cout << '*'; }
    }
    cout << "\n";
    return string(password);
}

string Bank::EnPass(const string& password) {
    const int shift = 4;
    string enc = password;
    for (char& digit : enc)
        digit = ((digit - '0') + shift) % 10 + '0';
    return enc;
}

string Bank::DePass(const string& enpassword) {
    const int shift = 4;
    string dec = enpassword;
    for (char& digit : dec)
        digit = ((digit - '0') - shift + 10) % 10 + '0';
    return dec;
}

string Bank::GenAccNum() {
    int randomNumber = rand() % 90000 + 10000;
    time_t currentTime = time(0);
    stringstream ss;
    ss << randomNumber << currentTime;
    string full = ss.str();
    return full.substr(full.length() - 5);
}


int Bank::menu1() {
    int choice;
    cout << "\n BANK OF DEUS \n";
    cout << "1. REGISTER\n";
    cout << "2. TRANSACTION\n\n";
    cout << "PRESS 0 TO EXIT\n";
    cin >> choice;
    system("pause");
    system("cls");
    return choice;
}

int Bank::menu2() {
    int choice;
    cout << "1. BALANCE\n";
    cout << "2. WITHDRAW\n";
    cout << "3. DEPOSIT\n";
    cout << "4. TRANSFER FUNDS\n";
    cout << "5. CHANGE PIN\n";
    cout << "6. EXIT\n";
    cin >> choice;
    system("pause");
    system("cls");
    return choice;
}


void Bank::registerA() {
    Account acc;

    cout << "REGISTRATION\n";
    cout << "NAME: ";       cin >> acc.name;
    cout << "BIRTHDAY: ";   cin >> acc.birthday;

    do {
        cout << "CONTACT NUMBER: ";
        cin >> acc.contactNumber;
        if (acc.contactNumber.size() != 11)
            cout << "NUMBER MUST BE 11 DIGITS\n";
    } while (acc.contactNumber.size() != 11);

    do {
        cout << "INITIAL DEPOSIT: ";
        cin >> acc.balance;
        if (acc.balance < 5000)
            cout << "Deposit must be at least 5000.\n";
    } while (acc.balance < 5000);

    acc.accountNumber = GenAccNum();
    cout << "ACCOUNT NUMBER: " << acc.accountNumber << "\n";

    string rawPass = PassWOrd();
    acc.encryptedPassword = EnPass(rawPass);

    accounts.push_back(acc);

    FileManager::saveAccounts(accounts);
    FileManager::appendToCard(acc, acc.encryptedPassword);

    cout << "REGISTERED SUCCESSFULLY\n";
}


bool Bank::logIn() {
    if (!FileManager::cardInserted()) {
        cout << "Insert Card\n";
        system("pause");
        system("cls");
        return false;
    }

    string inputAccn;
    cout << "Enter Account Number: ";
    cin >> inputAccn;


    int foundIndex = -1;
    for (int i = 0; i < (int)accounts.size(); ++i) {
        if (accounts[i].accountNumber == inputAccn) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        cout << "Account not found.\n";
        system("pause");
        system("cls");
        return false;
    }

    string inputPass = PassWOrd();


    string cardEncPass = FileManager::readPassFromCard(inputAccn);
    string fileEncPass = accounts[foundIndex].encryptedPassword;

    string decCard = DePass(cardEncPass);
    string decFile = DePass(fileEncPass);

    if (inputPass == decCard || inputPass == decFile) {
        loggedInIndex = foundIndex;    //
        cout << "LOGIN SUCCESSFUL.\n";
        return true;
    } else {
        cout << "Incorrect password.\n";
        system("pause");
        system("cls");
        return false;
    }
}


void Bank::displayBalance() {

    Account& acc = accounts[loggedInIndex];
    cout << "\n--- ACCOUNT DETAILS ---\n";
    cout << "Name:           " << acc.name          << "\n";
    cout << "Account Number: " << acc.accountNumber << "\n";
    cout << "Balance:        " << acc.balance       << "\n";
    cout << "-----------------------\n";
    system("pause");
    system("cls");
}


bool Bank::isWithdrawalAllowed(int amount) {
    return (amount <= accounts[loggedInIndex].balance) &&
           (amount == 20 || amount == 50 || amount == 100 ||
            amount == 500 || amount == 1000);
}


void Bank::withdraw() {
    int amount;
    cout << "Current Balance: " << accounts[loggedInIndex].balance << "\n";
    cout << "Enter amount to withdraw (20, 50, 100, 500, 1000): ";
    cin >> amount;

    if (!isWithdrawalAllowed(amount)) {
        cout << "Invalid withdrawal amount.\n";
        return;
    }

    accounts[loggedInIndex].balance -= amount;
    FileManager::saveAccounts(accounts);

    cout << "Withdrawal successful. Updated balance: "
         << accounts[loggedInIndex].balance << "\n";
    system("pause");
    system("cls");
}


void Bank::Deposit() {
    int amount;
    cout << "Current Balance: " << accounts[loggedInIndex].balance << "\n";
    cout << "Enter amount to deposit: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid deposit amount.\n";
        return;
    }

    accounts[loggedInIndex].balance += amount;
    FileManager::saveAccounts(accounts);

    cout << "Deposit successful. Updated balance: "
         << accounts[loggedInIndex].balance << "\n";
    system("pause");
    system("cls");
}


void Bank::transferFunds() {
    cout << "Current Balance: " << accounts[loggedInIndex].balance << "\n";

    string recipientAccn;
    cout << "Enter recipient's account number: ";
    cin >> recipientAccn;


    int recipientIndex = -1;
    for (int i = 0; i < (int)accounts.size(); ++i) {
        if (accounts[i].accountNumber == recipientAccn) {
            recipientIndex = i;
            break;
        }
    }

    if (recipientIndex == -1) {
        cout << "Recipient's account not found.\n";
        return;
    }

    int transferAmount;
    cout << "Enter the amount to transfer: ";
    cin >> transferAmount;

    if (transferAmount <= 0 || transferAmount > accounts[loggedInIndex].balance) {
        cout << "Invalid transfer amount.\n";
        return;
    }

    accounts[loggedInIndex].balance -= transferAmount;
    accounts[recipientIndex].balance += transferAmount;

    FileManager::saveAccounts(accounts);

    cout << "Transfer successful. Your updated balance: "
         << accounts[loggedInIndex].balance << "\n";
    system("pause");
    system("cls");
}


void Bank::changePin() {
    string newPass = PassWOrd();
    accounts[loggedInIndex].encryptedPassword = EnPass(newPass);
    FileManager::saveAccounts(accounts);    // OPT #3
    cout << "PIN changed successfully.\n";
    system("pause");
    system("cls");
}


int main() {
    srand(static_cast<unsigned int>(time(0)));

    Bank bank;

    while (true) {
        int choice1 = bank.menu1();

        switch (choice1) {
            case 1:
                bank.registerA();
                break;

            case 2: {
                bool loggedIn = false;
                while (!loggedIn)
                    loggedIn = bank.logIn();

                int choice2;
                do {
                    choice2 = bank.menu2();
                    switch (choice2) {
                        case 1: bank.displayBalance();   break;
                        case 2: bank.withdraw();         break;
                        case 3: bank.Deposit();          break;
                        case 4: bank.transferFunds();    break;
                        case 5: bank.changePin();        break;
                        case 6: cout << "Logging out...\n"; break;
                        default: cout << "Invalid choice.\n";
                    }
                } while (choice2 != 6);
                break;
            }

            case 0:
                cout << "Come Again!\n";
                return 0;

            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
