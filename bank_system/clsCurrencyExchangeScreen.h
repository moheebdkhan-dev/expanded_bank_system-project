#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchangeScreen :
    public clsScreen
{
private:
    enum enCurrencyExchangeOptions {
		eListCurrencies = 1, eFindCurrency = 2, eUpdateCurrencyRate = 3, eCurrencyCalculator = 4, eGoBackToMainMenu = 5
    };
    
	static void _ShowCurrencyExchangeMenu() {
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t\t\tCurrency Exchange Menu";
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t [1] Show Currencies List\n";
		cout << "\t\t\t\t [2] Find Currency\n";
		cout << "\t\t\t\t [3] Update Currency Rate\n";
		cout << "\t\t\t\t [4] Currency Calculator\n";
		cout << "\t\t\t\t [5] Go Back to Main Menu\n";
		cout << "\n\t\t\t\t=========================================\n";

    }

	static enCurrencyExchangeOptions _ReadUserOption() {
		cout << "\nChoose what do you want to do? [1 - 5] ";
		short Option = clsInputValidate::ReadNumberBetween<int>
		(1, 5, "Enter a number between [1 - 5] ");
		return (enCurrencyExchangeOptions)Option;
	}

	static void _GoBackToCurrencyExchangeMenu() {
		cout << "\nPress any key to go back to Currency Exchange menu...\n";
		system("pause>0");
		ShowCurrencyExchangeScreen();
	}

	static void _ShowCurrenciesList() {
		clsCurrenciesListScreen::ShowCurrenciesListScreen();
	}

	static void _FindCurrency() {
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _UpdateCurrencyRate() {
		clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
	}

	static void _CurrencyCalculator() {
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}


	static void _PerformCurrencyExchangeMenuOption(enCurrencyExchangeOptions Option) {
		switch (Option) {
		case enCurrencyExchangeOptions::eListCurrencies:
		{
			system("cls");
			_ShowCurrenciesList();
			_GoBackToCurrencyExchangeMenu();
			break;
		}
		case enCurrencyExchangeOptions::eFindCurrency:
		{
			system("cls");
			_FindCurrency();
			_GoBackToCurrencyExchangeMenu();
			break;
		}
		case enCurrencyExchangeOptions::eUpdateCurrencyRate:
		{	system("cls");
			_UpdateCurrencyRate();
			_GoBackToCurrencyExchangeMenu();
			break;
		}
		case enCurrencyExchangeOptions::eCurrencyCalculator:
		{
			system("cls");
			_CurrencyCalculator();
			_GoBackToCurrencyExchangeMenu();
			break;
		}
		}

	}
public:
    static void ShowCurrencyExchangeScreen() {
		system("cls");
        _DrawScreenHeader("Currency Exchange Screen");
		_ShowCurrencyExchangeMenu();
		_PerformCurrencyExchangeMenuOption(_ReadUserOption());
    }
};

