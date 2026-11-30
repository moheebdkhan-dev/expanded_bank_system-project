#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsUpdateCurrencyRateScreen :protected clsScreen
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
	static bool _UpdateCurrencyRate(clsCurrency& Currency) {
		double NewRate;
		cout << "\nUpdate Rate\n";
		cout << "--------------------------------\n";
		cout << "Enter New Rate : ";
		NewRate = clsInputValidate::ReadNumber<double>("Invalid input, Enter again:");
		cout << "Are you sure you want to update this currency rate? y,n ";
		char Answer = clsString::ReadChar();
		if (Answer == 'y' || Answer == 'Y') {
			Currency.UpdateExchangeRate(NewRate);
			return true;
		}
		return false;
	}
public:
	static void ShowUpdateCurrencyRateScreen() {
		_DrawScreenHeader("Update Currency Rate Screen");

		string CurrCode;
		cout << "\nEnter Currency Code: ";
		CurrCode = clsString::ReadString();

		clsCurrency Currency = clsCurrency::FindCurrencyByCode(CurrCode);
		while (Currency.IsEmpty()) {
			cout << "\nCurrency with Code (" << CurrCode << ") does not exist!, Enter another Code: ";
			CurrCode = clsString::ReadString();
			Currency = clsCurrency::FindCurrencyByCode(CurrCode);
		}
		_PrintCurrencyDetails(Currency);
		
		if (_UpdateCurrencyRate(Currency)) {
			cout << "\nCurrency Rate was updated successfully :-)\n";
			_PrintCurrencyDetails(Currency);
		}
		else {
			cout << "\nOperation was cancelled\n";
		}
		
	}
};

