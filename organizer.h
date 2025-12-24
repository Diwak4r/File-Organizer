#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <ctime>
#include <algorithm>
#include <direct.h>
#include <sys/stat.h>

using namespace std;

class FileOrganizer {
private:
    string sourceFolder;
    string destinationFolder;
    map<string, string> fileCategories;
    vector<string> organizedFiles;
    map<string, int> statistics;
    vector<pair<string, string>> undoLog;  // for undo feature
    
    string getFileExtension(const string& filename);
    string getCurrentDateTime();
    void initializeCategories();
    void createFolder(const string& folderPath);
    string generateUniqueFileName(const string& destPath, const string& fileName);
    void logOperation(const string& operation);
    
public:
    FileOrganizer(const string& source, const string& destination);
    
    void organizeFiles();
    void displayStatistics();
    void createTestFiles();
    void showCategories();
    void undoLastOperation();
    
    string getSourceFolder() { return sourceFolder; }
    string getDestinationFolder() { return destinationFolder; }
};

#endif