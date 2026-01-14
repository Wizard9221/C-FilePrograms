// CPPFilePractice3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Example 9.3 with exercises 9.3.1-2

#include <iostream>
#include <fstream>

#define COL_WIDTH 80

void write_to_file(std::fstream &fs);
int get_int(int default_value);

int main()
{
    char fileName[FILENAME_MAX];

    std::cout << "Put in a file name: ";
    std::cin.getline(fileName, FILENAME_MAX);

    std::fstream fbin(fileName, std::ios::binary | std::ios::out);
    if (!fbin) 
    {
        std::cout << "Could not open " << fileName;
        return -1;
    }
    write_to_file(fbin);
    
    fbin.close();
    return 0;
}

int get_int(int default_value)
{
    char s[COL_WIDTH + 1];
    std::cin.getline(s, COL_WIDTH);
    if (strlen(s) == 0) return default_value;
    return atoi(s);
}

void write_to_file(std::fstream &fs) 
{
    bool loop_flag = true;
    int loop_tally = 0;
    char input;
    int n = 0;
    char name[20];
    int age = 0;
    int recsize = sizeof(name) + sizeof(int);

    while (loop_flag) 
    {
        if (loop_tally > 0) 
        {
            std::cout << "Would you like to put in another record? Type 'y' for yes ";
            std::cin >> input;
            if (input == 'Y' || input == 'y') loop_flag = false;
        }
        std::cout << "Put in the record number of the file: ";
        n = get_int(0);

        //get data from end user.
        std::cout << "Write in your name: ";
        std::cin.getline(name, 20);
        std::cout << "and your age: ";
        age = get_int(0);

        //write data to file
        fs.seekp(n * recsize);
        fs.write(name, sizeof(name) - 1);
        fs.write((char*)(&age), sizeof(int));
        loop_tally++;
    }
}