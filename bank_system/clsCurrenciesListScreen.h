#pragma once
#include "clsScreen.h"
#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsCurrenciesListScreen :protected clsScreen
{
private:
    static void PrintCurrencyRecordLine(clsCurrency Currency)
    {

        cout << setw(8) << left << "" << "| " << setw(30) << left << Currency.getCountry();
        cout << "| " << setw(8) << left << Currency.getCode();
        cout << "| " << setw(45) << left << Currency.getCurrencyName();
        cout << "| " << setw(10) << left << Currency.getExchangeRate();

    }

public:
    static void ShowCurrenciesListScreen() {
        _DrawScreenHeader("Currencies List Screen");
        vector <clsCurrency> vCurrencies = clsCurrency::LoadCurrenciesDataFromFile();
        cout << "\t\t\t\t\t\t" << vCurrencies.size() << " Currency(s)" << endl;
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(45) << "Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_______________________________________________\n" << endl;

        if (vCurrencies.size() == 0)
            cout << "\t\t\t\tNo Currencies Available In the System!";
        else

            for (clsCurrency Currency : vCurrencies)
            {

                PrintCurrencyRecordLine(Currency);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_______________________________________________\n" << endl;


    }
};



