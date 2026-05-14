#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <vector>
#include"clsInputValidate.h"
using namespace std;

class clsAddClientScreen :protected clsScreen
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
      static void _ReadClientInfo(clsBankClient& Client)
      {
          cout << "\nEnter FirstName: ";
          Client.FirstName = clsInputValidate::ReadString();

          cout << "\nEnter LastName: ";
          Client.LastName = clsInputValidate::ReadString();

          cout << "\nEnter Email: ";
          Client.Email = clsInputValidate::ReadString();

          cout << "\nEnter Phone: ";
          Client.Phone = clsInputValidate::ReadString();

          cout << "\nEnter PinCode: ";
          Client.PinCode = clsInputValidate::ReadString();

          cout << "\nEnter Account Balance: ";
          Client.AccountBalance = clsInputValidate::ReadFloatNumber();
      }


public:
    static void ShowAddCleintScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }


        clsScreen::_DrawScreenHeader("\tAdd Clinet Screen");

        cout << "Enter AccountNumber ";
        string AccNumber="";
        AccNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccNumber))
        {
            cout << "AccountNumber is already exist ,choose anthor one \n ";
            AccNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::GetAddNewClient(AccNumber);

        _ReadClientInfo(Client);

        clsBankClient::enSaveResults SaveResult = Client.Save();

        switch (SaveResult)
        {
        case clsBankClient::svFaildEmptyObject:
        {
            cout << "Error Account not Added cuz it's Empty \n"; break;
        }
        case clsBankClient::svFailAccountNumberExist:
        {
            cout << "add failed cuz, Account numre already Exist \n";
            break;
        }
        case clsBankClient::svSucceeded:
        {
            cout << "Add succeeded \n";
            _PrintClient(Client);
            break;
        }
        }
    }


};

