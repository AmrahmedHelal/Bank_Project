#pragma once
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsScreen.h"

class clsTransferScreen:protected clsScreen
{

	static void _PrintclientCard(clsBankClient client)
	{
		cout << "Cleint Card:\n";
		cout << "  ___________________________________\n";
		cout << "Full Name  : " << client.FullName();
		cout << "\nAccNumber  : " << client.AccountNumber();
		cout << "\nBalance    : " << client.AccountBalance;
		cout << "\n___________________________________\n";
	
	}

	static string _ReadAccountNumber(string massg)
	{
		string AccountNumber = "";
		cout << "\n"<<massg;
		cin >> AccountNumber;
		return AccountNumber;
	
	}

	static clsBankClient _FindAccNUmber(string massg)
	{
		string AccountNumber = _ReadAccountNumber(massg);

		while (!clsBankClient::IsClientExist(AccountNumber))
		{

			cout << "\nClient with AccountNumber [" << AccountNumber << "] does not exist.\n";
			AccountNumber = _ReadAccountNumber(massg);
		}

		clsBankClient client = clsBankClient::Find(AccountNumber);
		_PrintclientCard(client);
		return client;
	}

	static float ReadAmount(clsBankClient FromClient)
	{
		float Amount;

		cout << "\nEnter Transfer Amount? ";

		Amount = clsInputValidate::ReadFloatNumber();

		while (Amount > FromClient.AccountBalance)
		{
			cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";
			Amount = clsInputValidate::ReadFloatNumber();
		}
		return Amount;
	}
public :
	static void  ShowTransferScreen()
	{
		_DrawScreenHeader(" Transfer Screen");
		clsBankClient FromClient = _FindAccNUmber("Please Enter Account Number to Transfer From : ");
		clsBankClient ToClient = _FindAccNUmber("Please Enter Account Number to Transfer TO : ");

		while (FromClient.AccountNumber() == ToClient.AccountNumber())
		{
			cout << "\nYou Can't Transfer Money to your Self! ";
			ToClient = _FindAccNUmber("Please Enter Account Number to Transfer TO : ");
		}

		float amount = ReadAmount(FromClient);
	
		cout << "Are u sure do you want to perform this Operation y/n? "; char c = 'n';
		cin >> c;
		if (tolower(c) == 'y')
		{
			FromClient.Transfer(amount,ToClient);
			cout << "Transfer Done Succeefully.\n";

			_PrintclientCard(FromClient);
			_PrintclientCard(ToClient);
		}
		else
		{
			cout << "OPeration Was Canceled \n";
		}

		
		


	}
};

