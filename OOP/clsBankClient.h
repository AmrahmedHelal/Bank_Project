#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"clsPerson.h"
#include"clsString.h"
#include"clsDate.h"
#include"Global.h"
using namespace std;

class clsBankClient: public clsPerson
{
private:

	enum enMode { EmptyMode = 0 ,UpdateMode=1,AddMode=2,DeleteMode=3};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedforDelete = false;

	

	static clsBankClient _ConvertLinetoClientObject(string line, string seperator = "#//#")
	{
		vector<string>Vclient = clsString::Split(line,seperator);

		return clsBankClient ( enMode::UpdateMode,Vclient[0],Vclient[1],Vclient[2],Vclient[3],Vclient[4],Vclient[5],stof(Vclient[6]) );
	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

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

			for (clsBankClient &C : vClients)
			{
				if (C._MarkedforDelete == false)
				{
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();

		}

	}



	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() ==_AccountNumber)
			{
				C = *this;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);

	}
	void _Add()
	{
	   
    	_AddDataLineToFile( _ConverClientObjectToLine(*this));
	
	}

	string _PerpareTransferTORecord(float Amount, clsBankClient Tocleint, string Seperator = "#//#")
	{
		string Record = "";
		Record += clsDate::GetSystemDateTimeString() + Seperator;
		Record += AccountNumber() + Seperator;
		Record += Tocleint.AccountNumber() + Seperator;
		Record += to_string(Amount) + Seperator;
		Record += to_string(AccountBalance) + Seperator;
		Record += to_string(Tocleint.AccountBalance) + Seperator;
		Record += CurrentUser.UserName;

		return Record;

	}

	void _TransferLog(float Amount, clsBankClient Tocleint)
	{
		fstream file; string line = _PerpareTransferTORecord(Amount, Tocleint);
		file.open("TransferLog.txt", ios::out | ios::app);
		while (file.is_open())
		{
			file << line << endl;
			file.close();
		}


	}
	struct stTrnsferLogRecord;

	static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
	{
		stTrnsferLogRecord TrnsferLogRecord;

		vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
		TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
		TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
		TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
		TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
		TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
		TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
		TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

		return TrnsferLogRecord;

	}
public :
	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};
	static  vector <stTrnsferLogRecord> GetTransfersLogList()
	{
		vector <stTrnsferLogRecord> vTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			stTrnsferLogRecord TransferRecord;

			while (getline(MyFile, Line))
			{

				TransferRecord = _ConvertTransferLogLineToRecord(Line);

				vTransferLogRecord.push_back(TransferRecord);

			}

			MyFile.close();

		}

		return vTransferLogRecord;

	}


	clsBankClient(enMode Mode ,string firstname, string lastname, string email, string phone, string Accnumber, string pincode, float Accbalance) :
		clsPerson(firstname, lastname, phone, email)
	{
		_Mode = Mode;
		_AccountNumber = Accnumber;
		_AccountBalance = Accbalance;
		_PinCode = pincode;
	}
	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetAccountBalance(float Accountbalance)
	{
		_AccountBalance = Accountbalance;
	}
	float GetAccoountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = GetAccoountBalance, put = SetAccountBalance))float AccountBalance;

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode))string PinCode;


	static clsBankClient Find(string AccNumber)
	{
		fstream ClientFile; string line;
		ClientFile.open("Clients.txt", ios::in);

	    while(ClientFile.is_open())
	    { 
			while (getline(ClientFile,line))
			{
				clsBankClient cleint = _ConvertLinetoClientObject(line);
				if (cleint.AccountNumber() == AccNumber)
				{
					ClientFile.close();
					return cleint;
				}
			}
			ClientFile.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccNumber,string Pincode)
	{
		fstream ClientFile; string line;
		ClientFile.open("Clients.txt", ios::in);
	    while(ClientFile.is_open())
	    { 
			while (getline(ClientFile,line))
			{
				clsBankClient cleint = _ConvertLinetoClientObject(line);
				if (cleint.AccountNumber() == AccNumber&&cleint.PinCode==Pincode)
				{
					ClientFile.close();
					return cleint;
				}
			}
			ClientFile.close();
		}

		return _GetEmptyClientObject();
	}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	static bool IsClientExist(string Accountnumber)
	{
		clsBankClient clinet1 = clsBankClient::Find(Accountnumber);
		return (!clinet1.IsEmpty());
	}

	void Print()
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << FirstName;
		cout << "\nLastName    : " << LastName;
		cout << "\nFull Name   : " << FullName();
		cout << "\nEmail       : " << Email;
		cout << "\nPhone       : " << Phone;
		cout << "\nAcc. Number : " << _AccountNumber;
		cout << "\nPassword    : " << _PinCode;
		cout << "\nBalance     : " << _AccountBalance;
		cout << "\n___________________\n";

	}

	enum enSaveResults {svFaildEmptyObject=0,svFailAccountNumberExist=1,svSucceeded=2};

	enSaveResults Save()
	{
		switch (_Mode)
		{
		  case clsBankClient::EmptyMode:
		  {
			  return svFaildEmptyObject;

		  }

	    	case clsBankClient::UpdateMode:
		    {
			 _Update();	return svSucceeded;
	    	}

			case clsBankClient::AddMode:
			{
				if ( IsClientExist(_AccountNumber) )
				{
					return svFailAccountNumberExist;
				}
				_Add();

				_Mode = enMode::UpdateMode;

				return  svSucceeded;
			  
			}

		}
		
	}

    static 	clsBankClient GetAddNewClient(string Accnumber)
	{
		clsBankClient client = clsBankClient(AddMode, "", "", "", "", Accnumber, "", 0);
		
		return client;
	
	}
	 bool Delete()
	 {
		vector<clsBankClient>Vclient = _LoadClientsDataFromFile();
		for (clsBankClient& C : Vclient)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkedforDelete = true;	
			}
		}

		_SaveCleintsDataToFile(Vclient);

		*this = _GetEmptyClientObject();

		return true;
		
	 }

	 static  vector <clsBankClient>  GetClientsList()
	 {
		 return _LoadClientsDataFromFile();
	 }
	 static  double GetTotalBalances()
	 {
		 double totalBalance = 0;
		 vector<clsBankClient>Vclient = _LoadClientsDataFromFile();
		 for (clsBankClient& C : Vclient)
		 {
			 totalBalance += C.AccountBalance;
		 }
		 return totalBalance;
	 }
	 void Deposit(double Amount)
	 {
		 _AccountBalance += Amount;
		 Save();
	 }

	 bool Withdraw(double Amount)
	 {

		 if (_AccountBalance < Amount)
		 {
			 return false;
		 }
		 else
		 {
			 _AccountBalance -= Amount;
		    Save();
			return true;
		 }
		
	 }
	
	 bool Transfer(int Amount, clsBankClient& Toclient)
	 {
		 if (AccountBalance < Amount)
		 {
			 return false;
		 }
		 else
		 {
			 Withdraw(Amount);
			 Toclient.Deposit(Amount);
			 _TransferLog(Amount, Toclient);
			  return true;
		 }
	 
	 
	 }

};

