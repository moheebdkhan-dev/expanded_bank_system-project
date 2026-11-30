#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h"

using namespace std;

class clsCurrency
{
private:
	string _Country;
	string _Code;
	string _CurrencyName;
	double _ExchangeRate;


	enum enMode { eEmptyMode, eUseMode, eUpdateRateMode };
	enMode _Mode;

	static clsCurrency _ConvertLineToCurrencyObject(string Line) {
		vector<string> vCurrencyData;
		vCurrencyData = clsString::SplitString(Line, "#//#");
		return clsCurrency(enMode::eUseMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2], stod(vCurrencyData[3]));
	}
	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#") {
		string CurrencyRecord = "";
		CurrencyRecord += Currency.getCountry() + Seperator;
		CurrencyRecord += Currency.getCode() + Seperator;
		CurrencyRecord += Currency.getCurrencyName() + Seperator;
		CurrencyRecord += to_string(Currency.getExchangeRate());
		return CurrencyRecord;
	}
	static void _SaveCurrenciesDataToFile(vector<clsCurrency> vCurrencies, string FileName = "Currencies.txt") {
		fstream MyFile;
		MyFile.open(FileName, ios::out);//write Mode
		if (MyFile.is_open()) {
			for (clsCurrency& Currency : vCurrencies) {
				MyFile << _ConvertCurrencyObjectToLine(Currency) << endl;
			}
			MyFile.close();
		}
	}
	void _Update() {
		vector<clsCurrency> vCurrencies = LoadCurrenciesDataFromFile();
		for (clsCurrency& Currency : vCurrencies) {
			if (Currency.getCode() == _Code) {
				Currency = *this;
				break;
			}
		}
		_SaveCurrenciesDataToFile(vCurrencies);
	}
public:
	clsCurrency(enMode Mode, string Country, string Code, string CurrencyName, double ExchangeRate) {
		_Mode = Mode;
		_Country = Country;
		_Code = Code;
		_CurrencyName = CurrencyName;
		_ExchangeRate = ExchangeRate;
	}

	string getCountry() {
		return _Country;
	}

	string getCode() {
		return _Code;
	}

	string getCurrencyName() {
		return _CurrencyName;
	}

	double getExchangeRate() {
		return _ExchangeRate;
	}
	void UpdateExchangeRate(double ExchangeRate) {
		_ExchangeRate = ExchangeRate;
		_Update();
	}

	static vector<clsCurrency> LoadCurrenciesDataFromFile(string FileName = "Currencies.txt") {
		vector<clsCurrency> vCurrencies;
		fstream MyFile;
		MyFile.open(FileName, ios::in);//read Mode
		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				vCurrencies.push_back(Currency);
			}
			MyFile.close();
		}
		return vCurrencies;
	}

	static clsCurrency FindCurrencyByCode(string Code, string FileName = "Currencies.txt") {
		Code = clsString::UpperAllString(Code);
		fstream MyFile;
		MyFile.open(FileName, ios::in);//read Mode
		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.getCode()) == Code) {
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return clsCurrency(enMode::eEmptyMode, "", "", "", 0);
	}
	static clsCurrency FindCurrencyByCountry(string Country, string FileName = "Currencies.txt") {
		Country = clsString::UpperAllString(Country);
		fstream MyFile;
		MyFile.open(FileName, ios::in);//read Mode
		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.getCountry()) == Country) {
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return clsCurrency(enMode::eEmptyMode, "", "", "", 0);
	}

	static double AmountFromUsdTo(clsCurrency DestCurrency, double Amount) {
		return Amount * DestCurrency.getExchangeRate();
	}

	bool IsEmpty() {
		return (_Mode == enMode::eEmptyMode);
	}

	double ConvertToUsd(double Amount) {
		return Amount / _ExchangeRate;
	}
	double ConvertToAnotherCurrency(double Amount, clsCurrency Currency2) {
		double AmountInUsd = ConvertToUsd(Amount);
		if (Currency2.getCode() == "USD") {
			return AmountInUsd;
		}
		return AmountInUsd * Currency2.getExchangeRate();
	}
};

