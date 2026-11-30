#pragma once
#include <iostream>
#include <string>
#include "Global.h"
#include "clsDate.h"

using namespace std;

class clsScreen
{
protected:
	 static void _DrawScreenHeader(string Title) {
		cout << "\n\t\t\t---------------------------------------------------------\n";
		cout << "\t\t\t\t\t\t" << Title << endl;
		cout << "\t\t\t---------------------------------------------------------\n";
		cout << "\t\t\tUsername : " + ::LoggedinUser.Username << endl;
		cout << "\t\t\tDate : "<< clsDate::DateToString(clsDate()) << endl;
	}
	 static bool _IsAllowedToAccess(clsUser::enPermissions Permission) {
		 if ((LoggedinUser.Permissions & Permission) != Permission) {
			 cout << "\n\t\t\t---------------------------------------------------------\n";
			 cout << "\t\t\t\t\t\t Access Denied" << endl;
			 cout << "\t\t\t---------------------------------------------------------\n";
			 cout << "\nYou are not allowed to access this screen, Please contact your admin\n";
			 return false;
		 }
		 return true;
	 }
	
};

