#include <iostream>
#include "function.h"
#include <windows.h>
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    
    char path[] = "list.txt";
    size_t len;
    SONG* list = createArray(path, len);
    cout << "---WELCOME TO SONG CATALOG---\n\n";
    
    while (true) {
        char choice[6];
        cout << "You can watch all list of songs by typing 'LIST'\n";
        cout << "You can add new song by typing 'ADD'\n";
        cout << "You can delete song by typing 'DEL'\n" << "You can edit text of every song you want by typing 'EDIT'\n";
        cout << "You can watch text of your songs by typing 'SHOW'\n" << "You can search all song by one author by typing 'SBA'\n" << "or you can search the word or phrase in every song in the list by typing 'SBW'\n";
        cout << "You can at any time type 'STOP' to finish working with this catalog\n" << endl;
        cin.getline(choice, 6);

        if (strcmp(choice, "STOP") == 0)break;
        else if (strcmp(choice, "LIST") == 0) showSongList(list, len);
        else if (strcmp(choice, "ADD") == 0) addSong(path,list, len);		
        else if (strcmp(choice, "DEL") == 0) deleteSong(path, list, len);
        else if (strcmp(choice, "EDIT") == 0) editSongText(list, len);
        else if (strcmp(choice, "SHOW") == 0) {
            int no_line;
            showSongText(list, len, no_line);
        }
        else if (strcmp(choice, "SBA") == 0) searchByAuthor(list, len);
        else if (strcmp(choice, "SBW") == 0) searchByWord(list, len);
        else {
            cout << "***Wrong key phrase. Try again***" << endl;
        }
        cout << endl;
    }
}   