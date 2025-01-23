/*
  ==============================================================================

    CreateCSV.cpp
    Created: 25 Nov 2024 11:14:12pm
    Author:  Lina

  ==============================================================================
*/

#include "CreateCSV.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>


bool writeRecordToFile(std::string file_name, float field_one,float field_two, float field_three)
{
    std::ofstream file;
    file.open(file_name, std::ios_base::app);
    file << field_one <<","<< field_two << "," << field_three  << std::endl;
    file.close();
    return true;
}
