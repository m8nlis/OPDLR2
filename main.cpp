#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <map>

using namespace std;

int main()
{
	ifstream input("input_file.json");
	string line;
	string all_file;
	int counter = 0;

	while (getline(input, line))
	{
		if (line.length() == 0)
			continue;
		int start = line.find_first_not_of(" \t\r\n\v\f");
		if (start == std::string::npos)
			line.clear();
		else
			line.erase(0, start);
		all_file += line;
	}
	input.close();

	int wallet_index = all_file.find("\"wallet\"") + 10;
	int amount_index = all_file.find("\"amount\"") + 9;
	int strategy_index = all_file.find("\"strategy\"") + 11;

	string str1 = all_file.substr(wallet_index, amount_index - wallet_index - 1 - 9);
	string str2 = all_file.substr(amount_index, strategy_index - amount_index - 1 - 11);
	string str3 = all_file.substr(strategy_index, all_file.length() - strategy_index - 2);

	string temp = "";
	map<int, int> data;
	int num1 = -1, num2 = -1;
	for (int i = 0; i < str1.length(); i++)
	{
		if ((str1[i] == ',') || (str1[i] == '[') || (str1[i] == ']'))
		{
			if (num1 == -1 && temp != "")
			{
				num1 = stoi(temp);
				temp = "";
			}
			else if (num2 == -1 && temp != "")
			{
				num2 = stoi(temp);
				data.insert({num1, num2});
				temp = "";
				num1 = -1;
				num2 = -1;
			}
		}
		else
			temp += str1[i];
	}

	int amount = stoi(str2);

	string resulting_str = "[{\"dispense\": ";
	if (str3.find("MAX"))
	{
		int taken = 0;
		for (auto iter = data.rbegin(); iter != data.rend(); ++iter)
		{
			if (amount < iter->first)
			{
				continue;
			}
			else
			{
				int full = amount / iter->first;
				if (full <= iter->second)
				{
					taken += full * iter->first;
				}
				else
				{
					taken += iter->second * iter->first;
				}
				amount -= taken;
				resulting_str += "[" + to_string(iter->first) + "," + to_string(taken / iter->first) +"],";
			}
		}
		if (amount != 0)
			resulting_str = "[{\"dispense\": [] ";
	}
	else if (str3.find("MIN"))
	{
		int taken = 0;
		for (auto iter = data.begin(); iter != data.end(); ++iter)
		{
			if (amount < iter->first)
			{
				continue;
			}
			else
			{
				int full = amount / iter->first;
				if (full <= iter->second)
				{
					taken += full * iter->first;
				}
				else
				{
					taken += iter->second * iter->first;
				}
				amount -= taken;
				resulting_str += "[" + to_string(iter->first) + "," + to_string(taken / iter->first) + "],";
			}
		}
		if (amount != 0)
			resulting_str = "[{\"dispense\": [] ";
	}

	resulting_str = resulting_str.substr(0, resulting_str.length() - 1);
	resulting_str += "}]";

	ofstream output("output_file.json");
	output << resulting_str;
	output.close();

	return 0;
}