#pragma once
#include<iostream>
using namespace std;

class clsPerson
{
	string _FirstName;
	string _LastName;
	string _Phone;
	string _Email;

public :

	clsPerson(string firstname, string lastname, string phone, string email)
	{
		_FirstName = firstname;
		_LastName = lastname;
		_Phone = phone;
		_Email = email;
	}
	string FullName()
	{
		return _FirstName + _LastName;
}
	void SetFirstName(string firstname)
	{
		_FirstName = firstname;
	}
	string GetFisrtName()
	{
		return _FirstName;
	}	
	__declspec(property(get = GetFisrtName, put = SetFirstName))string FirstName;

	void SetLastName(string lastname)
	{
		_LastName = lastname;
	}
	string GetLastName()
	{
		return _LastName;
	}	
	__declspec(property(get = GetLastName, put = SetLastName))string LastName;

	void SetPhone(string phone)
	{
	     _Phone = phone;
	}
	string GetPhone()
	{
		return _Phone;
	}
	__declspec(property(get = GetPhone, put = SetPhone))string Phone;

	void SetEmail(string Email)
	{
	     _Email = Email;
	}
	string GetEmail()
	{
		return _Email;
	}
	__declspec(property(get = GetEmail, put = SetEmail))string Email;
};

