#pragma once
#include <iostream>
#include <string>

using namespace std;

class clsInputValidate
{
public:
	template <typename T> static bool IsNumberBetween(T num, T From, T To) {
		return (num >= From && num <= To);
	}
	
	template <typename T> static T ReadNumber(string ErrMessage) {
		T x;
		cin >> x;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrMessage;
			cin >> x;
		}
		return x;
	}

	template <typename T> static T ReadNumberBetween(T from, T to, string Message) {
		T x = ReadNumber<T>(Message);
		while (!IsNumberBetween<T>(x, from, to)) {
			cout << Message;
			x = ReadNumber<T>(Message);
		}
		return x;
	}

	static bool IsDateBetween();// add body later when clsDate is complete
	static bool IsValidDate();// add body later when clsDate is complete
};

