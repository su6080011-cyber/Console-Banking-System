/*
 * FileHandler.h
 * Purpose: Declares file handling functions for data persistence
 * Syllabus concepts: function prototypes, reference parameters
 */

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "Bank.h"

// Save all bank data to file
void saveBankData(Bank& bank);

// Load bank data from file
void loadBankData(Bank& bank);

#endif