#pragma once
#include<vector>
#include<iostream>
#include<fstream>
#include"clsString.h"


using namespace std;
//"Currencies"
class clsCurrency
{
private:
	
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;
    enum enMode { EmptyMode =0,UpdateMode=1};
	enMode _Mode;


	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "",0);
	}

	static clsCurrency _ConvertLinetoCurrencyObject(string line, string seperator = "#//#")
	{
		vector<string>vCurrencyData = clsString::Split(line, seperator);

		return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],stof(vCurrencyData[3]) );
	}

	

	static vector<clsCurrency> _LoadCurrencyDataFromFile()
	{

		string line = "";
		vector<clsCurrency> VCurrency;
		fstream file;
		file.open("Currencies.txt", ios::in);//read mode
		while (file.is_open())
		{
			while (getline(file,line))
			{
				clsCurrency Currency = _ConvertLinetoCurrencyObject(line);
				VCurrency.push_back(Currency);
			}
			file.close();
		}
		return VCurrency;
	}

	static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{


		string UserRecord = "";
		UserRecord += Currency._Country + Seperator;
		UserRecord += Currency._CurrencyCode + Seperator;
		UserRecord += Currency._CurrencyName + Seperator;
		UserRecord += to_string(Currency._Rate);

		return UserRecord;

	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency> VCurrency)
	{

		string line = "";
		fstream file;
		file.open("Currencies.txt", ios::out);//overWritemode
		while (file.is_open())
		{
			for (clsCurrency& L : VCurrency)
			{
				line = _ConverCurrencyObjectToLine(L);
				file << line << endl;
			}

			file.close();
		}
	}

	 void _Update()
	 {
		 vector <clsCurrency> _vCurrencys;
		 _vCurrencys = _LoadCurrencyDataFromFile();

		 for (clsCurrency& C : _vCurrencys)
		 {
			 if (C.CurrencyCode() == CurrencyCode())
			 {
				 C = *this;
				 break;
			 }

		 }

		 _SaveCurrencyDataToFile(_vCurrencys);

	 }
public :
    string Country()
	{
		return _Country;
	}    
	string CurrencyCode()
	{
		return _CurrencyCode;
	} 
	string CurrencyName()
	{
		return _CurrencyName;
	} 
	float GetRate()
	{
		return _Rate;
	}
	float SetRate(float rate)
	{
		_Rate = rate;
	}
	__declspec(property(get = GetRate, put = SetRate))float Rate;

	clsCurrency(enMode Mode ,string Country,string Code,string Name,float rate )
	{
		_Rate = rate;
		_Country = Country;
		_CurrencyCode = Code;
		_CurrencyName = Name;
		_Mode = Mode;
	}

	static   clsCurrency FindByCode(string CurrencyCode)
	{

		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (Currency.CurrencyCode() == CurrencyCode)
				{
					MyFile.close();
					return Currency;
				}
			}

			MyFile.close();

		}

		return _GetEmptyCurrencyObject();

	}

	static   clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllString(Country);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.Country()) == Country)
				{
					MyFile.close();
					return Currency;
				}

			}

			MyFile.close();

		}

		return _GetEmptyCurrencyObject();

	}

	void UpdateRate(float rate)
	{
		_Rate = rate;
		_Update();
	
	}
     bool IsEmpty()
     {
    	 return (_Mode == enMode::EmptyMode);
    
     }

	static bool IsCurrencyExist(string CountryCode)
	{
		clsCurrency Currency = clsCurrency::FindByCode(CountryCode);
		return (!Currency.IsEmpty());
	}

	static vector<clsCurrency> GetCurrencyList()
	{
		return _LoadCurrencyDataFromFile();
	}

	float ConvertToUSD(float Amount)
	{
		return (float)(Amount / Rate);
	}

	float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode() == "USD")
		{
			return AmountInUSD;
		}

		return (float)(AmountInUSD * Currency2.Rate);

	}

};

