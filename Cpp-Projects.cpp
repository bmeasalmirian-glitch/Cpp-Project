using namespace std;
#include <iostream>
#include <conio.h>
#include <ctime>
#include <string>
#include <Windows.h>

struct Date {
    int day, month, year;
};
Date GetDate() {//Get today's date from the system
    time_t now = time(0);
    struct tm local_time;

    localtime_s(&local_time, &now);
    Date today;

    today.year = 1900 + local_time.tm_year;
    today.month = local_time.tm_mday;
    today.day = 1 + local_time.tm_mon;
    cout << "todays history: " << today.day << "/" << today.month << "/" << today.year << endl;
    return today;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////
class Med {
    string DrugName;
    double cost;
    Date expireday;
public:
    Med() {}

    Med(bool a) {//Get drug information
        if (a) {
            cout << "Enter the name of drug:" << endl;
            getline(cin, DrugName);
            cout << "Enter the expiration date (day month year):" << endl;
            cin >> expireday.day;
            cout << "/";
            cin >> expireday.month;
            cout << "/";
            cin >> expireday.year;
            cout << "Enter the cost of the drug:" << endl;
            cin >> cost;
            cin.ignore();
        }
    }
    friend class Patient;
    friend class Specialpatient;
    void ShowDrug() {//Drug display
        cout << "Name of the drug: " << DrugName << endl;
        cout << "Expired date: " << expireday.day << "/" << expireday.month << "/" << expireday.year << endl;
    }
    bool CompareDate(Med m) {
        Date d = m.expireday;
        if (expireday.year != d.year) return expireday.year > d.year;
        if (expireday.month != d.month) return expireday.month > d.month;
        return expireday.day >= d.day;
    }
};
/////////////////////////////////////////////////////////////////////////////////////////////////////
class Patient {
protected:
    string Name;
    string Nationalcode;
    Med meds[3];
public:
    Patient() {}

    Patient(bool b) {// Get patient information
        if (b) {
            cout << "Enter patient's name:" << endl;
            getline(cin, Name);
            cout << "Enter patient's national code :" << endl;
            cin.ignore();
            getline(cin, Nationalcode);
            Med m;
            for (int i = 0; i < 3; i++) {
                cout << "Medication number:" << i + 1 << endl;
                meds[i] = Med(true);
            }
        }
    }
    friend class Specialpatient;
    void Showpatient() {//Display patient information
        Date today = GetDate();
        system("cls");
        cout << "The patient's name:" << Name << endl;
        cout << "Patient national code:" << Nationalcode << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Drug" << i + 1 << ":" << endl;
            meds[i].ShowDrug();
            if (meds[i].expireday.year < today.year ||
                (meds[i].expireday.year == today.year && meds[i].expireday.month < today.month) ||
                (meds[i].expireday.year == today.year && meds[i].expireday.month == today.month && meds[i].expireday.day < today.day)) {
                cout << "Expire!\n";
            }
            else {
                cout << "Not Expire!\n";
            }

            cout << "The cost of drug: " << meds[i].cost << endl;
        }
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////
class Specialpatient :public Patient {
    string Filecode;
    double treatmentcost;
    double Drugcost() {
        double total = 0;
        for (int i = 0; i < 3; i++) {
            total += meds[i].cost;
        }
        return total;
    }
public:
    Specialpatient() : Patient(true) {
        cout << "Enter the file number: " << endl;
        cin >> Filecode;
        cin.ignore();
    }
    void ShowSpecialpatient() {
        Showpatient();
        double totalcost = Drugcost();
        if (totalcost > 100000000) {
            cout << "Warning : cost more than one hundred million!" << endl;
        }
        cout << "File number :" << Filecode << endl;
    }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////
void main() {
    cout << "Enter the requested information about the first patient" << endl << endl;
    Specialpatient sp;
    system("cls");
    cout << "The result of the first patient's information" << endl;
    sp.ShowSpecialpatient();
    Sleep(2000);
    system("cls");
    cout << "Enter the requested information about the secound patient" << endl << endl;
    Specialpatient s;
    system("cls");
    cout << "The result of the secound patient's information" << endl;
    s.ShowSpecialpatient();
    Sleep(5000);
    system("cls");
    cout << "Enter the requested information about the third patient" << endl << endl;
    Specialpatient p;
    system("cls");
    cout << "The result of the third patient's information" << endl;
    p.ShowSpecialpatient();
    Sleep(5000);
    system("cls");
    _getch();
}