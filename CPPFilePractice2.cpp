// CPPFilePractice2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Example 9.2 with exercises 9.2.1 and 9.2.2

#include <iostream>
#include <fstream>

#define COL_WIDTH 80

void convert_toUpper(char *input);
int lineTally;

int main()
{
    int c;
    char filename[FILENAME_MAX];
    char inputLine[COL_WIDTH + 1];

    std::cout << "Put in a file name and press ENTER: ";
    std::cin.getline(filename, FILENAME_MAX);

    std::ifstream fileIn(filename);

    if (!fileIn) 
    {
        std::cout << filename << "couldn't be opened!" << std::endl;
        return -1;
    }

    lineTally = 24;

    while (true) 
    {
        for (int i = 1; i <= lineTally && !fileIn.eof(); i++) 
        {
            fileIn.getline(inputLine, COL_WIDTH);
            convert_toUpper(inputLine);
            std::cout << inputLine << std::endl;
        }

        if (fileIn.eof()) break;

        std::cout << "More? Press 'q' and enter to quit";
        std::cout << "also, you can put in a number to tell me how many lines you want me to read: ";
        std::cin.getline(inputLine, COL_WIDTH);
        c = inputLine[0];
        if (c == 'Q' || c == 'q') break;
        else if (isdigit(c)) lineTally = atoi(inputLine);
    }
    return 0;
}

void convert_toUpper(char *in) 
{
    int l = strlen(in);

    for (int a = 0; a < l; a++) 
    {
        in[a] = toupper(in[a]);
    }
}