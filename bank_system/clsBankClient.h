#pragma once
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class clsBankClient : public clsPerson
{
private:
	// this enum to tell me if the client is empty or not when i search for client.
	enum enMode { eEmptyMode, eUpdateMode, eAddNewClientMode };
	enMode _Mode;

	string _AccountNumber, _PinCode;
	double _AccountBalance;

	bool _MarkForDelete = false;
	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData;
		vClientData = clsString::SplitString(Line, Seperator);

		return clsBankClient(enMode::eUpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}
	static string _ConvertClientObjectToLine(clsBankClient Client, string Delim = "#//#") {
		string ClientLine = "";
		ClientLine += Client.FirstName + Delim;
		ClientLine += Client.LastName + Delim;
		ClientLine += Client.Email + Delim;
		ClientLine += Client.Phone + Delim;
		ClientLine += Client.getAccountNumber() + Delim;
		ClientLine += Client.PinCode + Delim;
		ClientLine += to_string(Client.AccountBalance);
		return ClientLine;

	}

	static  vector <clsBankClient> _LoadClientsDataFromFile()
	{
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return vClients;
	}

	static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrite
		string DataLine;
		if (MyFile.is_open())
		{
			for (clsBankClient C : vClients)
			{
				if (!C._MarkForDelete) {
					// here we save only client that are not marked for delete.
					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}
			MyFile.close();
		}
	}

	void _SaveClientToFile() {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);
		if (MyFile.is_open()) {
			MyFile << _ConvertClientObjectToLine(*this) << endl;
			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();
		for (clsBankClient& C : _vClients)
		{
			if (C.getAccountNumber() == getAccountNumber())
			{
				C = *this;
				break;
			}
		}
		_SaveCleintsDataToFile(_vClients);
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::eEmptyMode, "", "", "", "", "", "", 0);
	}

	string _MakeTransferDataLog(string DateTime, clsBankClient DestinationClient, double AmountToTransfer, string Username, string Delim = "#//#") {
		string DataLine = "";
		DataLine += (DateTime + Delim);
		DataLine += (_AccountNumber + Delim);
		DataLine += (DestinationClient.getAccountNumber() + Delim);
		DataLine += (to_string(AmountToTransfer) + Delim);
		DataLine += (to_string(_AccountBalance) + Delim);
		DataLine += (to_string(DestinationClient.getAccountBalance()) + Delim);
		DataLine += (Username);
		return DataLine;
	}
	void _RegisterTransferDataLog(string DataLog, string FileName = "TransferLogs.txt") {
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);
		if (MyFile.is_open()) {
			MyFile << DataLog << endl;
			MyFile.close();
		}
	}
public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, double Balance) :clsPerson(FirstName, LastName, Email, Phone) {
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = Balance;
	}

	// read-only property
	string getAccountNumber()
	{
		return _AccountNumber;
	}

	void setPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string getPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = getPinCode, put = setPinCode)) string PinCode;

	void setAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	float getAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = getAccountBalance, put = setAccountBalance)) float AccountBalance;

	bool IsEmpty() {
		return _Mode == enMode::eEmptyMode;
	}

	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.getAccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{



		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.getAccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}

			}

			MyFile.close();

		}
		return _GetEmptyClientObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, ClientAddedSuccessfully = 2, FaildAccNumberInUse = 3 };

	// this save method for all crud operation, it operates the right operation depending on the enMode
	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::eEmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;
		}
		case enMode::eUpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;
		}
		case enMode::eAddNewClientMode:
			if (clsBankClient::DoesClientExist(_AccountNumber)) {
				return enSaveResults::FaildAccNumberInUse;
			}
			else {
				_SaveClientToFile();
				_Mode = enMode::eUpdateMode;
				return enSaveResults::ClientAddedSuccessfully;
			}
		}
	}

	void Deposit(double amount) {
		_AccountBalance += amount;
		Save();
	}

	// Here clients are by ref to update clients in transfer screen after transfering is done.
	
	bool Transfer(clsBankClient& ClientToTransferTo, double Amount) {
		if (Amount > AccountBalance) {
			return false;
		}
		Withdraw(Amount);
		ClientToTransferTo.Deposit(Amount);
		_RegisterTransferDataLog(_MakeTransferDataLog(clsDate::GetDateTimeString(), ClientToTransferTo, Amount, ::LoggedinUser.Username));
		return true;
	}

	bool Withdraw(double amount) {
		if (amount > AccountBalance) {
			return false;
		}
		else {
			AccountBalance -= amount;
			Save();
		}
	}

	static bool DoesClientExist(string AccNumber) {
		clsBankClient Client1 = Find(AccNumber);
		return !(Client1.IsEmpty());
	}

	static clsBankClient GetAddNewClientObject(string AccNumber) {
		return clsBankClient(enMode::eAddNewClientMode, "", "", "", "", AccNumber, "", 0);
	}

	void Delete() {
		vector <clsBankClient> Clients = _LoadClientsDataFromFile();
		for (clsBankClient& C : Clients) {
			if (C.getAccountNumber() == _AccountNumber) {
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveCleintsDataToFile(Clients);
		*this = _GetEmptyClientObject();
	}

	static vector<clsBankClient> GetClientsList() {
		return _LoadClientsDataFromFile();
	}

	static double GetTotalBalances() {
		vector<clsBankClient> Clients = _LoadClientsDataFromFile();
		double TotalBalances = 0;
		for (clsBankClient& C : Clients)
		{
			TotalBalances += C.AccountBalance;
		}
		return TotalBalances;
	}

	struct stTransferDataRecord {
		string DateTime;
		string SrcAccNumber;
		string DestAccNumber;
		double AmountOfTransfer;
		double NewBalanceOfSrcClient;
		double NewBalanceOfDestClient;
		string Username;
	};
	static stTransferDataRecord _ConvertLineToTransferRecord(string Line) {
		vector<string> vSplittedLine = clsString::SplitString(Line, "#//#");
		stTransferDataRecord Record;
		Record.DateTime = vSplittedLine[0];
		Record.SrcAccNumber = vSplittedLine[1];
		Record.DestAccNumber = vSplittedLine[2];
		Record.AmountOfTransfer = stod(vSplittedLine[3]);
		Record.NewBalanceOfSrcClient = stod(vSplittedLine[4]);
		Record.NewBalanceOfDestClient = stod(vSplittedLine[5]);
		Record.Username = vSplittedLine[6];
		return Record;
	}
	static vector<stTransferDataRecord> _LoadTransferLogFromFile(string FileName = "TransferLogs.txt") {
		vector<stTransferDataRecord> vTransferLog;
		fstream MyFile;
		MyFile.open(FileName, ios::in);
		string Line;
		if (MyFile.is_open()) {
			while (getline(MyFile, Line)) {
				vTransferLog.push_back(_ConvertLineToTransferRecord(Line));
			}
			MyFile.close();
		}
		return vTransferLog;
	}
};

