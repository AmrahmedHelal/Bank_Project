#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen:protected clsScreen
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

public :

    static void ShowDeleteCleintScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }


        clsScreen::_DrawScreenHeader("\tDelete Clinet Screen");

        cout << "Enter AccountNumber u Wnat to Delete ";
        string AccNumber="";
        AccNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccNumber))
        {
            cout << "AccountNumber Not found, enter another one: ";
            AccNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccNumber);

        _PrintClient(Client);
       
        cout << "Are u sure you want to delete this Account y/n?  ";
        char c;
        cin >> c;
        if (tolower(c) == 'y')
        {

            if (Client.Delete())
            {
                cout << "\nClient Deleted Successfully :-)\n";

                _PrintClient(Client);
            }
            else
            {
                cout << "\nError Client Was not Deleted\n";

            }
        }

    }
};

