#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsCurrencyCalculatorScreen :protected clsScreen
{
private:
	static void _PrintCurrencyDetails(clsCurrency Currency) {
		cout << "\nCurrency Details:\n";
		cout << "-----------------------------------\n";
		cout << "Country: " << Currency.getCountry() << endl;
		cout << "Code: " << Currency.getCode() << endl;
		cout << "Name: " << Currency.getCurrencyName() << endl;
		cout << "Exchange Rate(1$): " << Currency.getExchangeRate() << endl;
		cout << "-----------------------------------\n";
	}
	static clsCurrency _ReadExistedCurrency() {
		string CurrCode = clsString::ReadString();
		clsCurrency Currency = clsCurrency::FindCurrencyByCode(CurrCode);
		while (Currency.IsEmpty()) {
			cout << "\nCurrency with Code (" << CurrCode << ") does not exist!, Enter another Code: ";
			CurrCode = clsString::ReadString();
			Currency = clsCurrency::FindCurrencyByCode(CurrCode);
		}
		return Currency;

	}
	static void _CalculateCurrency(clsCurrency Currency1, clsCurrency Currency2, double Amount) {
		cout << "\nConvert From: \n";
		_PrintCurrencyDetails(Currency1);
		cout << "\n" << Amount << " " << Currency1.getCode() << " = " << Currency1.ConvertToUsd(Amount) << " USD\n";
		cout << "\nConvert To: \n";
		_PrintCurrencyDetails(Currency2);
		cout << "\n" << Amount << " " << Currency1.getCode() << " = " << Currency1.ConvertToAnotherCurrency(Amount, Currency2) << " " << Currency2.getCode() << endl;
	}
public:
	static void ShowCurrencyCalculatorScreen() {
		system("cls");
		_DrawScreenHeader("Currency Calculator Screen");

		cout << "\nEnter the currency1 code: ";
		clsCurrency Currency1 = _ReadExistedCurrency();

		cout << "\nEnter the currency2 code: ";
		clsCurrency Currency2 = _ReadExistedCurrency();

		cout << "\nEnter amount to exchange : ";
		double Amount = clsInputValidate::ReadNumber<double>("Invalid input, Enter again: ");

		if (Currency2.getCode() == "USD") {
			_PrintCurrencyDetails(Currency1);
			cout << "\n" << Amount << " " << Currency1.getCode() << " = " << Currency1.ConvertToUsd(Amount) << " USD\n";
		}
		else
			_CalculateCurrency(Currency1, Currency2, Amount);

		char Answer;
		cout << "\nDo you want to perform another calculation? y,n ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			ShowCurrencyCalculatorScreen();
		}
	}
};

