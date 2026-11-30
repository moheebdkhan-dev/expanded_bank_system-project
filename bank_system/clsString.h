#pragma once
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class clsString
{
private:
	string _Value;
public:
	// constructors
	clsString() {
		_Value = "";
	}
	clsString(string Value) {
		_Value = Value;
	}
	// getters/setters
	string getValue() {
		return _Value;
	}
	void setValue(string Value) {
		_Value = Value;
	}
	__declspec(property(get = getValue, put = setValue)) string Value;

	static string ReadString() {
		string Str;
		getline(cin >> ws, Str);
		return Str;
	}

	static short CountWords(string Value) {
		short Count = 0;
		short pos;
		string subStr;
		while ((pos = Value.find(" ")) != string::npos) {
			subStr = Value.substr(0, pos + 1);
			Value.erase(0, pos + 1);
			if (subStr != " ") {
				Count++;
			}
		}
		if (!Value.empty()) {
			Count++;
		}
		return Count;
	}
	short CountWords() {
		return CountWords(this->_Value);
	}

	static vector<string> SplitString(string myString, string delim) {
		vector<string> vStringWords;
		short pos = 0;
		string sWord;
		while ((pos = myString.find(delim)) != string::npos) {
			sWord = myString.substr(0, pos);
			if (sWord != "") {
				vStringWords.push_back(sWord);
			}
			myString.erase(0, pos + delim.length());
		}
		if (myString != "") {
			vStringWords.push_back(myString);
		}
		return vStringWords;
	}
	vector<string> SplitString() {
		return SplitString(_Value, " ");
	}

	static char ReadChar() {
		char ch;
		cin >> ch;
		return ch;
	}

	static string TrimLeft(string S) {
		//while (S[0] == ' ') {
		//    S.erase(0, 1);
		//}
		// Method 2
		for (short i = 0; i < S.length(); i++) {
			if (S[i] != ' ') {
				return S.substr(i, S.length() - i);
			}
		}

		return "";
	}
	static string TrimRight(string S) {
		//while (S.back() == ' ') {
		//    S.erase(S.length() - 1, S.length());
		//}
		// Method 2
		for (short i = S.length() - 1; i >= 0; i--) {
			if (S[i] != ' ') {
				return S.substr(0, i + 1);
			}
		}
		return "";
	}
	static string Trim(string S) {
		return TrimRight(TrimLeft(S));
	}
	string TrimLeft() {
		return TrimLeft(_Value);
	}
	string TrimRight() {
		return TrimRight(_Value);
	}
	string Trim() {
		return TrimRight(TrimLeft());
	}

	static short CountCapitalLetters(string Value) {
		short count = 0;
		for (char ch : Value) {
			if (isupper(ch)) {
				count++;
			}
		}
		return count;
	}
	short CountCapitalLetters() {
		return CountCapitalLetters(_Value);
	}

	static short CountSmallLetters(string Value) {
		short count = 0;
		for (char ch : Value) {
			if (islower(ch)) {
				count++;
			}
		}
		return count;
	}
	short CountSmallLetters() {
		return CountSmallLetters(_Value);
	}

	static short CountSpesificLetter(string Value, char Ch) {
		short count = 0;
		for (char ch : Value) {
			if (ch == Ch) {
				count++;
			}
		}
		return count;
	}
	short CountSpesificLetter(char Ch) {
		return CountSpesificLetter(_Value, Ch);
	}

	static bool isVowel(char Ch) {
		return Ch == 'a' || Ch == 'o' || Ch == 'i' || Ch == 'u' || Ch == 'e';
	}
	static short CountVowels(string Value) {
		short count = 0;
		for (char ch : Value) {
			if (isVowel(tolower(ch))) {
				count++;
			}
		}
		return count;
	}
	short CountVowels() {
		return CountVowels(_Value);
	}

	static char InvertLetterCase(char character) {
		return isupper(character) ? tolower(character) : toupper(character);
	}
	static string InvertAllLettersCase(string S1) {
		for (short i = 0; i < S1.length();i++) {
			S1[i] = InvertLetterCase(S1[i]);
		}
		return S1;
	}
	void InvertAllLettersCase() {
		InvertAllLettersCase(_Value);
	}

	static string JoinString(string S[], short WordsNum, string Delim) {
		string MyStr = "";
		for (short i = 0; i < WordsNum; i++) {
			MyStr += (S[i] + Delim);
		}
		return MyStr.substr(0, MyStr.length() - Delim.length());
	}
	static string JoinString(vector<string> vWords, string Delim) {
		string MyString = "";
		for (string& s : vWords) {
			MyString += (s + Delim);
		}
		return MyString.substr(0, MyString.length() - Delim.length());
	}

	static short Length(string Value) {
		return Value.length();
	}
	short Length() {
		return Length(_Value);
	}

	static string LowerAllString(string S1) {
		for (char& c : S1) {
			c = tolower(c);
		}
		return S1;
	}
	void LowerAllString() {
		LowerAllString(_Value);
	}

	static string UpperAllString(string S1) {
		for (char& c : S1) {
			c = toupper(c);
		}
		return S1;
	}
	void UpperAllString() {
		_Value = UpperAllString(_Value);
	}

	static string LowerFirstLetterOfEachWords(string S1) {
		bool isFirstLetter = true;
		for (int i = 0; i < S1.length(); i++) {
			if (S1[i] != ' ' && isFirstLetter) {
				S1[i] = tolower(S1[i]);
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	void LowerFirstLetterOfEachWords() {
		_Value = LowerFirstLetterOfEachWords(_Value);
	}

	static string UpperFirstLetterOfEachWords(string S1) {
		bool isFirstLetter = true;
		for (int i = 0; i < S1.length(); i++) {
			if (S1[i] != ' ' && isFirstLetter) {
				S1[i] = toupper(S1[i]);
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	void UpperFirstLetterOfEachWords() {
		_Value = UpperFirstLetterOfEachWords(_Value);
	}

	static string RemovePunctuations(string S1) {
		string Str = "";
		for (char& ch : S1) {
			if (!ispunct(ch)) {
				Str.push_back(ch);
			}
		}
		return Str;
	}
	void RemovePunctuations() {
		_Value = RemovePunctuations(_Value);
	}

	static string ReplaceWord(string MyStr, string ReplaceFrom, string ReplaceTo, bool MatchCase = true) {
		// Problem 43
		short pos = MyStr.find(ReplaceFrom);
		// Teacher's methods (Problem 42)
		while (pos != std::string::npos) {
			MyStr = MyStr.replace(pos, ReplaceFrom.length(), ReplaceTo);
			pos = MyStr.find(ReplaceFrom);
		}
		return MyStr;
	}
	void ReplaceWord(string ReplaceFrom, string ReplaceTo, bool MatchCase = true) {
		_Value = ReplaceWord(_Value, ReplaceFrom, ReplaceTo, MatchCase);
	}

	static string ReverseWordsInString(string S1, string Delim) {
		string ReversedStr = "";
		vector<string> vWords = SplitString(S1, Delim);
		vector<string>::iterator iter = vWords.end();
		while (iter != vWords.begin()) {
			iter--;
			ReversedStr += (*iter + Delim);
		}
		return ReversedStr.substr(0, ReversedStr.length() - Delim.length());
	}
	void ReverseWordsInString(string Delim = " ") {
		_Value = ReverseWordsInString(_Value, Delim);
	}
};

