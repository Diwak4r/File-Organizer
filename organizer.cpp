#include "organizer.h"
#include <dirent.h>
#include <windows.h>

// check if file exists
bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

// check if folder exists
bool directoryExists(const string& path) {
    DWORD attrib = GetFileAttributesA(path.c_str());
    return (attrib != INVALID_FILE_ATTRIBUTES && (attrib & FILE_ATTRIBUTE_DIRECTORY));
}

// copy file from src to dst
bool copyFile(const string& source, const string& dest) {
    ifstream src(source, ios::binary);
    ofstream dst(dest, ios::binary);
    
    if (!src.is_open() || !dst.is_open()) {
        return false;
    }
    
    dst << src.rdbuf();
    src.close();
    dst.close();
    return true;
}

// constructor
FileOrganizer::FileOrganizer(const string& source, const string& destination) {
    sourceFolder = source;
    destinationFolder = destination;
    
    initializeCategories();
    createFolder(destinationFolder);
    
    // set all stats to 0
    statistics["Images"] = 0;
    statistics["Documents"] = 0;
    statistics["Videos"] = 0;
    statistics["Audio"] = 0;
    statistics["Archives"] = 0;
    statistics["Programs"] = 0;
    statistics["Others"] = 0;
}

// setup all file types and their categories
void FileOrganizer::initializeCategories() {
    // image files
    fileCategories[".jpg"] = "Images";
    fileCategories[".jpeg"] = "Images";
    fileCategories[".png"] = "Images";
    fileCategories[".gif"] = "Images";
    fileCategories[".bmp"] = "Images";
    fileCategories[".svg"] = "Images";
    fileCategories[".webp"] = "Images";
    
    // document files
    fileCategories[".pdf"] = "Documents";
    fileCategories[".doc"] = "Documents";
    fileCategories[".docx"] = "Documents";
    fileCategories[".txt"] = "Documents";
    fileCategories[".rtf"] = "Documents";
    fileCategories[".ppt"] = "Documents";
    fileCategories[".pptx"] = "Documents";
    fileCategories[".xls"] = "Documents";
    fileCategories[".xlsx"] = "Documents";
    
    // video files
    fileCategories[".mp4"] = "Videos";
    fileCategories[".avi"] = "Videos";
    fileCategories[".mkv"] = "Videos";
    fileCategories[".mov"] = "Videos";
    fileCategories[".wmv"] = "Videos";
    fileCategories[".flv"] = "Videos";
    fileCategories[".webm"] = "Videos";
    
    // audio files
    fileCategories[".mp3"] = "Audio";
    fileCategories[".wav"] = "Audio";
    fileCategories[".flac"] = "Audio";
    fileCategories[".aac"] = "Audio";
    fileCategories[".ogg"] = "Audio";
    fileCategories[".m4a"] = "Audio";
    
    // compressed files
    fileCategories[".zip"] = "Archives";
    fileCategories[".rar"] = "Archives";
    fileCategories[".7z"] = "Archives";
    fileCategories[".tar"] = "Archives";
    fileCategories[".gz"] = "Archives";
    
    // program files
    fileCategories[".exe"] = "Programs";
    fileCategories[".msi"] = "Programs";
    fileCategories[".deb"] = "Programs";
    fileCategories[".dmg"] = "Programs";
    fileCategories[".apk"] = "Programs";
}

// get extension from filename like .jpg or .pdf
string FileOrganizer::getFileExtension(const string& filename) {
    size_t dotPos = filename.find_last_of('.');
    if (dotPos != string::npos) {
        string ext = filename.substr(dotPos);
        // convert to lowercase
        for (size_t i = 0; i < ext.length(); i++) {
            ext[i] = tolower(ext[i]);
        }
        return ext;
    }
    return "";
}

// get current time for log file
string FileOrganizer::getCurrentDateTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string timeStr(dt);
    timeStr.pop_back();  // remove newline
    return timeStr;
}

// create folder if not exists
void FileOrganizer::createFolder(const string& folderPath) {
    if (!directoryExists(folderPath)) {
        if (_mkdir(folderPath.c_str()) == 0) {
            cout << "Created folder: " << folderPath << endl;
        } else {
            cout << "Couldnt create folder: " << folderPath << endl;
        }
    }
}

// if file already exists, add _1, _2 etc
string FileOrganizer::generateUniqueFileName(const string& destPath, const string& fileName) {
    string fullPath = destPath + "/" + fileName;
    
    if (!fileExists(fullPath)) {
        return fileName;
    }
    
    // file exists so we need new name
    size_t dotPos = fileName.find_last_of('.');
    string name = fileName.substr(0, dotPos);
    string ext = fileName.substr(dotPos);
    
    int count = 1;
    string newName;
    
    do {
        newName = name + "_" + to_string(count) + ext;
        fullPath = destPath + "/" + newName;
        count++;
    } while (fileExists(fullPath));
    
    return newName;
}

// write to log file
void FileOrganizer::logOperation(const string& operation) {
    ofstream logFile(destinationFolder + "/organizer_log.txt", ios::app);
    if (logFile.is_open()) {
        logFile << "[" << getCurrentDateTime() << "] " << operation << endl;
        logFile.close();
    }
}

// main organize function
void FileOrganizer::organizeFiles() {
    cout << "\n=== Starting File Organization ===" << endl;
    cout << "Source: " << sourceFolder << endl;
    cout << "Destination: " << destinationFolder << endl;
    
    if (!directoryExists(sourceFolder)) {
        cout << "Error: Source folder not found!" << endl;
        return;
    }
    
    // clear undo log
    undoLog.clear();
    
    int totalFiles = 0;
    int movedFiles = 0;
    
    WIN32_FIND_DATAA fileData;
    HANDLE hFind;
    
    string searchPath = sourceFolder + "\\*";
    hFind = FindFirstFileA(searchPath.c_str(), &fileData);
    
    if (hFind == INVALID_HANDLE_VALUE) {
        cout << "Error: Cant access source folder!" << endl;
        return;
    }
    
    do {
        // skip folders, only process files
        if (!(fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            totalFiles++;
            string fileName = fileData.cFileName;
            string ext = getFileExtension(fileName);
            
            // find category for this file
            string category = "Others";
            if (fileCategories.find(ext) != fileCategories.end()) {
                category = fileCategories[ext];
            }
            
            // create category folder
            string categoryPath = destinationFolder + "/" + category;
            createFolder(categoryPath);
            
            // get unique name if needed
            string newFileName = generateUniqueFileName(categoryPath, fileName);
            string srcPath = sourceFolder + "/" + fileName;
            string dstPath = categoryPath + "/" + newFileName;
            
            // copy then delete original
            if (copyFile(srcPath, dstPath)) {
                if (remove(srcPath.c_str()) == 0) {
                    organizedFiles.push_back(fileName + " -> " + category + "/" + newFileName);
                    undoLog.push_back(make_pair(dstPath, srcPath));
                    statistics[category]++;
                    movedFiles++;
                    
                    cout << "Moved: " << fileName << " -> " << category << "/" << newFileName << endl;
                    logOperation("Moved: " + fileName + " to " + category + "/" + newFileName);
                } else {
                    cout << "Warning: Copied but couldnt delete: " << fileName << endl;
                }
            } else {
                cout << "Error moving " << fileName << endl;
                logOperation("Error moving " + fileName);
            }
        }
    } while (FindNextFileA(hFind, &fileData) != 0);
    
    FindClose(hFind);
    
    cout << "\n=== Done! ===" << endl;
    cout << "Total files: " << totalFiles << endl;
    cout << "Files moved: " << movedFiles << endl;
    
    logOperation("Done. Total: " + to_string(totalFiles) + ", Moved: " + to_string(movedFiles));
}

// undo the last organize operation
void FileOrganizer::undoLastOperation() {
    cout << "\n=== Undo Operation ===" << endl;
    
    if (undoLog.empty()) {
        cout << "Nothing to undo!" << endl;
        return;
    }
    
    int count = 0;
    
    // go backwards through the log
    for (int i = undoLog.size() - 1; i >= 0; i--) {
        string currentPath = undoLog[i].first;
        string originalPath = undoLog[i].second;
        
        if (copyFile(currentPath, originalPath)) {
            if (remove(currentPath.c_str()) == 0) {
                cout << "Restored: " << originalPath << endl;
                count++;
            }
        }
    }
    
    // clear everything
    undoLog.clear();
    organizedFiles.clear();
    for (auto& s : statistics) {
        s.second = 0;
    }
    
    cout << "\nDone! " << count << " files restored." << endl;
    logOperation("Undo: " + to_string(count) + " files restored");
}

// show statistics
void FileOrganizer::displayStatistics() {
    cout << "\n=== Statistics ===" << endl;
    cout << "Category\t\tFiles" << endl;
    cout << "--------------------------------" << endl;
    
    for (auto& stat : statistics) {
        cout << stat.first << "\t\t" << stat.second << endl;
    }
    
    cout << "\nFiles organized:" << endl;
    for (size_t i = 0; i < organizedFiles.size(); i++) {
        cout << "  " << organizedFiles[i] << endl;
    }
}

// show all categories
void FileOrganizer::showCategories() {
    cout << "\n=== File Categories ===" << endl;
    
    map<string, vector<string>> catExts;
    for (auto& p : fileCategories) {
        catExts[p.second].push_back(p.first);
    }
    
    for (auto& cat : catExts) {
        cout << "\n" << cat.first << ":" << endl;
        cout << "  ";
        for (size_t i = 0; i < cat.second.size(); i++) {
            cout << cat.second[i];
            if (i < cat.second.size() - 1) cout << ", ";
        }
        cout << endl;
    }
}

// create sample test files
void FileOrganizer::createTestFiles() {
    cout << "\n=== Creating Test Files ===" << endl;
    
    vector<string> testFiles;
    testFiles.push_back("document.pdf");
    testFiles.push_back("photo.jpg");
    testFiles.push_back("song.mp3");
    testFiles.push_back("video.mp4");
    testFiles.push_back("backup.zip");
    testFiles.push_back("notes.txt");
    testFiles.push_back("slides.pptx");
    testFiles.push_back("random.xyz");
    
    createFolder(sourceFolder);
    
    for (size_t i = 0; i < testFiles.size(); i++) {
        string path = sourceFolder + "/" + testFiles[i];
        ofstream f(path);
        if (f.is_open()) {
            f << "Test file: " << testFiles[i] << endl;
            f.close();
            cout << "Created: " << testFiles[i] << endl;
        }
    }
    
    cout << "Files created in: " << sourceFolder << endl;
}