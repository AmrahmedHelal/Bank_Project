#pragma once
#include"clsUser.h"
#include <iostream>
#include "clsScreen.h"
#include <vector>
#include"clsInputValidate.h"
#include"Global.h"

class clsUpdateUserScreen: protected clsScreen
{
private:


    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\nEnter FirstName: ";
        User.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter LastName: ";
        User.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        User.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        User.Phone = clsInputValidate::ReadString();

        cout << "\nEnter Password: ";
        User.Password = clsInputValidate::ReadString();

        cout << "\nEnter Permission: ";
        User.Permissions = _ReadPermissionsToSet();
    }

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }

    static int _ReadPermissionsToSet()
    {

        short Permissions = 0;
        char Answer = 'n';


        cout << "\nDo you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {


            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\nAdd New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\nTransactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }

        cout << "\nCurrency Exchange? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pCurrencyExchange;
        }

        return Permissions;

    }


 public:
   static void ShowUpdateUserScreen()
   {
        clsScreen::_DrawScreenHeader("Update Client Screen");

        cout << "Enter UserName u Wnat to Update ";
        string UserName;
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "UserName Not found, enter another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);

        _PrintUser(User);

        cout << "\nUpdate User Info:\n";
        cout << "__________________________\n";


        _ReadUserInfo(User);

        if (CurrentUser.UserName == User.UserName)
        {
            //save changes while reunig 
            // ÚÚáÔÇä áãÇ ÊÍÏË æÊÏÎá ÊÇäí åæ ÈíÏÎá È ÇáÌáæÈÇá ãÔ ÈÇáÝÇíá ÇäÇ åäÇ ÈÍÏË ÇáÌáÉÈÇá ßãÇä 
            // áæ åãÇ äÝÓ ÇáíæÒÑ 
            CurrentUser = User;
        }

        clsUser::enSaveResults SaveResult = User.Save();

        switch (SaveResult)
        {
        case clsUser::svFaildEmptyObject:
        {
            cout << "Error User not Updated  cuz it's Empty \n"; break;
        }
        case clsUser::svFaildUserExists:
        {
            cout << "add failed cuz, USer name already Exist \n";
            break;
        }
        case clsUser::svSucceeded:
        {
            cout << "Update succeeded \n";
            _PrintUser(User);
            break;
        }
        }
   }
};

