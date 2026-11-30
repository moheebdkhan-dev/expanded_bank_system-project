#pragma once

#include <iostream>

using namespace std;

class clsUtil
{
public:
    static void Srand() {
        srand((unsigned)time(NULL));
    }

    static int RandomNumber(int from, int to) {
        return rand() % (to - from + 1) + from;
    }

    enum enCharType { eSmallLetter, eCapitalLetter, eSpecialChar, eDigit, eMixChars };
    static char GetRandomChar(enCharType Type) {
        switch (Type) {
        case enCharType::eCapitalLetter:
            return char(RandomNumber(65, 90));
        case enCharType::eSmallLetter:
            return char(RandomNumber(97, 122));
        case enCharType::eSpecialChar:
            return char(RandomNumber(32, 47));
        case enCharType::eDigit:
            return char(RandomNumber(48, 57));
        default:
            return GetRandomChar((enCharType)RandomNumber(0, 3));
        }
    }

    static string GenerateWord(enCharType CharType, short Length) {
        string Word = "";
        for (int i = 0; i < Length;i++) {
            Word = Word + GetRandomChar(CharType);
        }
        return Word;
    }

    static string GenerateKey(enCharType Type) {
        string Key = "";
        for (int i = 0; i < 4; i++) {
            Key = Key + GenerateWord(Type, 4);
            if (i < 3) Key = Key + '-';
        }
        return Key;
    }

    static void GenerateKeys(int NumberOfKeys, enCharType Type) {
        for (int i = 1; i <= NumberOfKeys; i++)
            cout << "Key [" << i << "] : " << GenerateKey(Type) << endl;
    }

    static void Swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }
    static void Swap(float* a, float* b) {
        float temp = *a;
        *a = *b;
        *b = temp;
    }
    static void Swap(double& a, double& b) {
        double temp = a;
        a = b;
        b = temp;
    }
    static void Swap(string& a, string& b) {
        string temp = a;
        a = b;
        b = temp;
    }
    static void Swap(char& a, char& b) {
        char temp = a;
        a = b;
        b = temp;
    }
    // add swap date here later.

    static void ShuffleArray(int arr[], int ArrayLength) {
        for (int i = 0; i < ArrayLength; i++) {
            Swap(arr[RandomNumber(1, ArrayLength) - 1], arr[RandomNumber(1, ArrayLength) - 1]);
        }
    }
    static void ShuffleArray(string arr[], int ArrayLength) {
        for (int i = 0; i < ArrayLength; i++) {
            Swap(arr[RandomNumber(1, ArrayLength) - 1], arr[RandomNumber(1, ArrayLength) - 1]);
        }
    }

    static void FillArrayWithRandomNumbers(int arr[], int Length, int From, int To) {
        for (int i = 0; i < Length; i++) {
            arr[i] = RandomNumber(From, To);
        }
    }

    static void FillArrayWithRandomWords(string arr[], int Length, enCharType Type, int WordLen) {
        for (int i = 0; i < Length; i++) {
            arr[i] = GenerateWord(Type, WordLen);
        }
    }

    static void FillArrayWithRandomKeys(string keysArray[], int KeysNumber, enCharType Type) {
        for (int i = 0; i < KeysNumber; i++) {
            keysArray[i] = GenerateKey(Type);
        }
    }

    static string Tabs(short NumOfTabs) {
        string Tab = "";
        for (short i = 0; i < NumOfTabs; i++)
        {
            Tab += "\t";
        }
        return Tab;
    }

    static string EncryptText(string Text, short EncryptionKey) {
        string EncryptedText = "";
        for (int i = 0; i < Text.length(); i++) {
            char CharAfterEncryption = char(int(Text[i]) + EncryptionKey);
            EncryptedText = EncryptedText + CharAfterEncryption;
        }
        return EncryptedText;
    }
    static string DecryptText(string Text, short EncryptionKey) {
        for (int i = 0; i < Text.length(); i++) {
            Text[i] = char(int(Text[i]) - EncryptionKey);
        }
        return Text;
    }


    static string NumberToText(long long Num) {
        if (Num == 0) {
            return "";
        }
        if (Num > 0 && Num < 19) {
            string Nums[] = { "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten"
            , "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
            };
            return Nums[Num];
        }
        if (Num >= 20 && Num <= 99) {
            string Nums[] = { "", "", "Twenty", "Thirty", "Fourty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninty" };
            return Nums[Num / 10] + " " + NumberToText(Num % 10);
        }
        if (Num >= 100 && Num <= 999) {
            string Nums[] = { "", "One hundred", "Two hundreds", "Three hundreds", "Four hundreds", "Five hundreds", "Six hundreds", "Seven hundreds", "Eight hundreds", "Nine hundreds" };
            return Nums[Num / 100] + ' ' + NumberToText(Num % 100);
        }
        if (Num >= 1000 && Num <= 1999) {
            return "One thousand " + NumberToText(Num % 1000);
        }
        if (Num >= 2000 && Num <= 999999) {
            return NumberToText(Num / 1000) + " thousands " + NumberToText(Num % 1000);
        }
        if (Num >= 1000000 && Num <= 1999999) {
            return "One million " + NumberToText(Num % 1000000);
        }
        if (Num >= 2000000 && Num <= 999999999) {
            return NumberToText(Num / 1000000) + " millions " + NumberToText(Num % 1000000);
        }
        if (Num >= 1000000000 && Num <= 1999999999) {
            return "One billion " + NumberToText(Num % 1000000000);
        }
        else {
            return NumberToText(Num / 1000000000) + " billions " + NumberToText(Num % 1000000000);
        }
    }

};

