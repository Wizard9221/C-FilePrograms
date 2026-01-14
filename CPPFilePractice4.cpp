// CPPFilePractice4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Example 9.4 with exercises 9.4.1-3
//Random-Access file read (and writing)
#include <iostream>
#include <fstream>
#include <limits>

int get_int(int default_val);
void readFromFile(std::fstream& fs);
void writeToFile(std::fstream& fs);
void getData(int& recNum, int& age, char* name);

int main()
{
	std::fstream fetched;
	char fileName[FILENAME_MAX];
	char in;

	std::cout << "Put in a file name: ";
	std::cin.getline(fileName, FILENAME_MAX);
	std::fstream fbin(fileName, std::ios::binary | std::ios::out);

	if (!fbin)
	{
		std::cout << "Couldn't open " << fileName;
		return -1;
	}

	while (true)
	{
		std::cout << "Would you like to read or write from the file?" << std::endl;
		std::cout << "Press w to write, r to read or something else to termiante: ";
		std::cin >> in;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		if (in == 'W' || in == 'w') writeToFile(fetched);
		else if (in == 'R' || in == 'r') readFromFile(fetched);
		else break;
	}
	fetched.close();

	return 0;
}

int get_int(int default_val)
{
	char input[81];

	std::cin.getline(input, 81);
	if (strlen(input) == 0) return default_val;
	return atoi(input);
}

void readFromFile(std::fstream& fs)
{
	int recNum;
	char name[20];
	int age;
	int recSize = sizeof(name) + sizeof(int);

	std::cout << "Put in the number of the record you want to read from: ";
	recNum = get_int(0);
	if (recNum < 0) return;

	fs.seekp(recNum * recSize);
	fs.read(name, sizeof(name) - 1);
	fs.read((char*)(&age), sizeof(int));

	std::cout << "The name is: " << name << std::endl;
	std::cout << "The age is: " << age << std::endl;
}

void writeToFile(std::fstream& fs)
{
	int recNum;
	int age;
	char name[20];
	int recsize = sizeof(name) + sizeof(int);

	getData(recNum, age, name);

	fs.seekp(recNum * recsize);
	fs.write(name, sizeof(name) - 1);
	fs.write((char*)(&age), sizeof(int));
}

void getData(int& recNum, int& age, char* name)
{
	std::cout << "get File record number to write to";
	recNum = get_int(0);

	std::cout << "How old are you?: ";
	age = get_int(0);

	std::cout << "And your name: ";
	std::cin.getline(name, sizeof(name) - 1);

}