#pragma warning(disable : 4996)
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "clsString.h"
#include <iomanip>

class clsDate
{
private:
    short _Day = 1;
    short _Month = 1;
    short _Year = 1900;

public:
    clsDate() {
        time_t t = time(0);
        tm* now = localtime(&t);
        _Year = now->tm_year + 1900;
        _Month = now->tm_mon + 1;
        _Day = now->tm_mday;

    }
    clsDate(string StrDate) {
        vector<string> SplittedDate = clsString::SplitString(StrDate, "/");
        _Day = stoi(SplittedDate[0]);
        _Month = stoi(SplittedDate[1]);
        _Year = stoi(SplittedDate[2]);
    }
    clsDate(short Day, short Month, short Year) {
        _Day = Day;
        _Month = Month;
        _Year = Year;
    }
    clsDate(short DayOrderInYear, short Year) {
        clsDate Date = GetDateFromDayOrderInYear(DayOrderInYear, Year);
        _Day = Date._Day;
        _Month = Date._Month;
        _Year = Date._Year;
    }

    static string GetDateTimeString() {
        time_t t = time(0);
        tm* now = localtime(&t);
        return clsDate().DateToString() + " - " + to_string(now->tm_hour) + ":" + to_string(now->tm_min) + ":" + to_string(now->tm_sec);
    }

    short getDay() {
        return _Day;
    }
    void setDay(short Day) {
        _Day = Day;
    }
    short getMonth() {
        return _Month;
    }
    void setMonth(short Month) {
        _Month = Month;
    }
    short getYear() {
        return _Year;
    }
    void setYear(short Year) {
        _Year = Year;
    }

    static bool IsLeapYear(short Year) {
        if (Year % 400 == 0) {
            return true;
        }
        else if (Year % 100 == 0) {
            return false;
        }
        else if (Year % 4 == 0) {
            return true;
        }
        else {
            return false;
        }
        return false;

    }
    bool IsLeapYear() {
        return IsLeapYear(this->_Year);
    }

    static short NumberOfDaysInMonth(short Month, short Year) {
        if (Month < 1 || Month>12) return 0;
        short NumberOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        return Month == 2 ? (IsLeapYear(Year) ? 29 : 28) : NumberOfDays[Month - 1];
    }
    short DaysInMonth() {
        return NumberOfDaysInMonth(this->_Month, this->_Year);
    }

    static short NumberOfHoursInMonth(short Year, short Month) {
        return NumberOfDaysInMonth(Year, Month) * 24;
    }
    short HoursInMonth() {
        return NumberOfHoursInMonth(_Year, _Month);
    }

    static int NumberOfMinutesInMonth(short Year, short Month) {
        return NumberOfHoursInMonth(Year, Month) * 60;
    }
    int MinutesInMonth() {
        return NumberOfMinutesInMonth(_Year, _Month);
    }

    static int NumberOfSecondsInMonth(short Year, short Month) {
        return NumberOfMinutesInMonth(Year, Month) * 60;
    }
    int SecondsInMonth() {
        return NumberOfSecondsInMonth(_Year, _Month);
    }

    static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short Year) {
        clsDate Date;
        Date._Year = Year;
        Date._Month = 1;
        short MonthCounter = 1;
        // decrease the DayOrderInYear by the DaysInMonth and increase the Month by one.
        short DaysInAMonth = NumberOfDaysInMonth(Year, MonthCounter);
        while (DayOrderInYear > DaysInAMonth) {
            DayOrderInYear -= DaysInAMonth;
            Date._Month++;
            MonthCounter++;
            DaysInAMonth = NumberOfDaysInMonth(Year, MonthCounter);
        }
        // the rest of the days is the day order in month.
        Date._Day = DayOrderInYear;
        return Date;
    }

    static string DateToString(clsDate Date) {
        return to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);
    }
    string DateToString() {
        return DateToString(*this);
    }

    static clsDate GetSystemDate() {
        return clsDate();
    }

    static bool IsValidDate(clsDate Date) {
        // check the month validation
        if (Date._Month > 12 || Date._Month < 0)
            return false;
        // check the day validation
        if (Date._Day > NumberOfDaysInMonth(Date._Year, Date._Month))
            return false;
        return true;
    }
    bool IsValid() {
        return IsValidDate(*this);
    }

    static int NumberOfDaysInYear(short Year) {
        return IsLeapYear(Year) ? 366 : 365;
    }
    int DaysInYear() {
        return NumberOfDaysInYear(_Year);
    }

    static int NumberOfHoursInYear(short Year) {
        return NumberOfDaysInYear(Year) * 24;
    }
    int HoursInYear() {
        return NumberOfHoursInYear(_Year);
    }

    static int NumberOfMinutesInYear(short Year) {
        return NumberOfHoursInYear(Year) * 60;
    }
    int MinutesInYear() {
        return NumberOfMinutesInYear(_Year);
    }

    static int NumberOfSecondsInYear(short Year) {
        return NumberOfMinutesInYear(Year) * 60;
    }
    int SecondsInYear() {
        return NumberOfSecondsInYear(_Year);
    }


    static short DayOfWeekOrder(short Year, short Month, short Day) {
        short a, y, m, d;
        a = (14 - Month) / 12;
        y = Year - a;
        m = Month + (12 * a) - 2;
        d = (Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
        return d;
    }
    short DayOfWeekOrder() {
        return DayOfWeekOrder(_Year, _Month, _Day);
    }

    static string DayNameOfWeek(short DayOfWeekOrder) {
        string DaysOfWeek[7] = { "Sunday", "Monday", "Tusday", "Wednsday", "Thursday", "Friday", "Saturday" };
        return DaysOfWeek[DayOfWeekOrder];
    }
    static string DayNameOfWeek(short Day, short Month, short Year) {
        string DaysOfWeek[7] = { "Sunday", "Monday", "Tusday", "Wednsday", "Thursday", "Friday", "Saturday" };
        return DaysOfWeek[DayOfWeekOrder(Year, Month, Day)];
    }
    string DayNameOfWeek() {
        return DayNameOfWeek(_Day, _Month, _Year);
    }

    static string MonthName(short MonthNum) {
        string Months[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
        return Months[MonthNum - 1];
    }
    string MonthName() {
        return MonthName(_Month);
    }

    static void PrintMonthCalendar(short Year, short Month) {
        short DayInWeekOrder = DayOfWeekOrder(Year, Month, 1);
        short MonthDays = NumberOfDaysInMonth(Year, Month);
        cout << "____________________" << MonthName(Month) << "____________________" << endl;
        cout << "\n  Sun  Mon  Tus  Wed  Thu  Fir  Sat  \n";
        for (short i = 0; i < DayInWeekOrder; i++) {
            cout << "     ";
        }
        short Counter = DayInWeekOrder;
        for (short i = 1; i <= MonthDays; i++) {
            cout << setw(5) << i;
            Counter++;
            if (Counter == 7) {
                cout << endl;
                Counter = 0;
            }
        }
        cout << "\n___________________________________________\n" << endl;
    }
    void PrintMonthCalendar() {
        PrintMonthCalendar(_Year, _Month);
    }


    static void PrintCalendarOfYear(short Year) {
        cout << "\n_____________________________________________\n";
        cout << "\n\t\tCalendar " << Year << "\n";
        cout << "\n_____________________________________________\n\n";
        for (short i = 1;i <= 12; i++) {
            PrintMonthCalendar(Year, i);
        }
    }
    void PrintCalendarOfYear() {
        PrintCalendarOfYear(_Year);
    }

    static short TotalDaysFromTheBeginningOfYear(short Year, short Month, short Day) {
        short TotalDays = Day;
        for (short i = 1; i < Month; i++) {
            TotalDays += NumberOfDaysInMonth(Year, i);
        }
        return TotalDays;
    }
    short TotalDaysFromTheBeginningOfYear() {
        return TotalDaysFromTheBeginningOfYear(_Year, _Month, _Day);
    }

    void Print() {
        cout << DateToString() << endl;
    }

    // other methods will be added later.
};
