#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;


class clsDepositeScreen:protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        return AccountNumber;
    }
public :

	static void ShowDepositeScreen()
	{
		clsScreen::_DrawScreenHeader("\tDeposite Screen");

        string AccountNumber = _ReadAccountNumber();
       
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client= clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "Enter the amount u want to Deposite ? : "; 
        double num = clsInputValidate::ReadDblNumber();

        cout << "Are u sure do you want to perform this transaction y/n? "; char c = 'n';
        cin >> c;
        if (tolower(c) == 'y')
        {
            Client.Deposit(num);
            cout << "Amount Depostied Succeefully.\n";
            cout << "\nYour Balance is : " << Client.AccountBalance;
          
        }
        else
        {
            cout << "OPeration Was Canceled \n";
        }

	}
};

