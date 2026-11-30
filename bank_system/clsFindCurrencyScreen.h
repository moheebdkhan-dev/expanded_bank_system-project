#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

class clsFindCurrencyScreen :protected clsScreen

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
	static void _FindByCode() {
		string Code;
		cout << "\nEnter Currency Code: ";
		Code = clsString::ReadString();
		clsCurrency Currency = clsCurrency::FindCurrencyByCode(Code);
		if (Currency.IsEmpty()) {
			cout << "\nCurrency with Code (" << Code << ") does not exist!\n";
		}
		else {
			_PrintCurrencyDetails(Currency);
		}
	}
	static void _FindByCountry() {
		string Country;
		cout << "\nEnter Currency Country: ";
		Country = clsString::ReadString();
		clsCurrency Currency = clsCurrency::FindCurrencyByCountry(Country);
		if (Currency.IsEmpty()) {
			cout << "\nCurrency of Country (" << Country << ") does not exist!\n";
		}
		else {
			_PrintCurrencyDetails(Currency);
		}
	}
public:
	static void ShowFindCurrencyScreen() {
		_DrawScreenHeader("Find Currency Screen");
		short Choice;
		cout << "\nFind Currency by: [1] Code, [2] Country: ";
		Choice = clsInputValidate::ReadNumberBetween<int>(1, 2, "Enter a number between [1 - 2] ");
		if (Choice == 1) {
			_FindByCode();
		}
		else if (Choice == 2) {
			_FindByCountry();
		}
	}
};

