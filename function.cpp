#include "function.h"
#include "struct.h"
#include <iostream>
using namespace std;

#define SIZE 50
#define BUFF_SIZE 256

SONG* createArray(char path[], size_t& len_arr)
{
	FILE* file;
	len_arr = 0;

	if ((fopen_s(&file, path, "rb")) != NULL) { 
		cout << "***The list could not be readed***" << endl;
		return NULL;
	}

	fseek(file, 0, SEEK_END);          //лічимо розмір файла
	long file_size = ftell(file);
	fseek(file, 0, SEEK_SET);          
	
	len_arr = file_size / sizeof(SONG);		// кількість пісень 
	if (len_arr == 0) {
		cout << "!!! This list is empty. Let's add 1st song :) !!!" << endl;
		fclose(file);
		return NULL;
	}

	SONG* arr = new SONG[len_arr];
	fread(arr, sizeof(SONG), len_arr, file);		//записуємо в масив данні типу SONG len_arr разів з файлу
	

	fclose(file);
	return arr;
}

void addSong(char path[], SONG*& arr, size_t& len_arr)
{
	FILE* file,* text;
	if ((fopen_s(&file, path, "ab")) != NULL) {			//будемо додавати у list
		cout << "***The list could not be opend to add item***"<<endl;
		return;
	}
	SONG* new_arr = new SONG[len_arr + 1];		//новий масив для +1 елементу
	for (size_t i = 0; i < len_arr; i++)
	{
		new_arr[i] = arr[i];
	}

	cout << "---Adding new song---\n" << "Type name of the song: ";		//отримали всю інформацію від користувача і додали до списку
	cin.getline(new_arr[len_arr].name, SIZE);
	cout << "Type author of the song: ";
	cin.getline(new_arr[len_arr].author, SIZE);
	cout << "Type year when the song was published (if you dont know, type '0'): ";
	unsigned short temp_year;
	cin >> temp_year;
	cin.ignore();

	new_arr[len_arr].year = temp_year;
	sprintf_s(new_arr[len_arr].path, "songs_txt/song_%d.txt", (int)len_arr);

	fwrite(&new_arr[len_arr], sizeof(SONG), 1, file);		//додали все до спсику з піснями
	fclose(file);

	delete[]arr;		//видаляєм старий масив
	arr = new_arr;

	if ((fopen_s(&text, new_arr[len_arr].path, "w")) != NULL) {			//будемо додавати у текст у файл з папки
		cout << "***The file could not be created to add text of song***";
		return;
	}

	char choice;
	cout << "How would you add song's text? Using the keyboard of load from file?\n___type 'k' for keyboard or 'f' for file___\n";
	cin >> choice;
	if (choice == 'k') {		//клавіатура
		cout << "Type the text of the song:\n___for finish typing, print 'END' on a new line___\n";
		char buff[BUFF_SIZE];
		while (true) {
			cin.getline(buff, BUFF_SIZE);

			if (strcmp(buff, "END") == 0)break;		// стоп слово
			fputs(buff, text);
			fputs("\n", text);
		}
	}
	else if (choice == 'f') {		//файл
		FILE* user_file;
		char user_path[SIZE];
		char buff[BUFF_SIZE];
		cout << "Type the path to the file: ";
		cin.ignore();
		cin.getline(user_path, SIZE);
		if (fopen_s(&user_file, user_path, "r") != NULL) {
			cout << "***Problem with opening your file***";
			fclose(text);
			return;
		}
		while (fgets(buff, BUFF_SIZE, user_file) != NULL) fputs(buff, text);		//переписуємо все з файлу юзера до нашого
		fclose(user_file);
	}
	fclose(text);
	cout << "!!! Song is added to the list !!!"<<endl;
	len_arr++;
}

void deleteSong(char path[], SONG*& arr, size_t& len_arr){
	if (len_arr == 0) {
		cout << "The list is already empty!\n";
		return;
	}

	size_t del_pos;
	cout << "---Deleting song---" << "\nType the song's No you want remove (1 to " << len_arr << "): ";
	cin >> del_pos;
	cin.ignore();

	if (del_pos < 1 || del_pos > len_arr) {		//перерівка на правильний індекс
		cout << "***Invalid number!***\n";
		return;
	}

	remove(arr[del_pos - 1].path);		//видаляємо файл з текстом пісні

	
	SONG* new_arr = new SONG[len_arr -1];		//новий масив для -1 елементу
	for (size_t i = 0; i < del_pos-1; i++)
	{
		new_arr[i] = arr[i];
	}
	for (size_t i = del_pos; i < len_arr; i++)
	{
		new_arr[i-1] = arr[i];
	}

	delete[]arr;		//видаляєм старий масив
	arr = new_arr;
	len_arr--;

	FILE* file;
	if ((fopen_s(&file, path, "wb")) != NULL) {		//переписуєм файл-список
		cout << "***The list could not be readed***";
		return;
	}
	for (size_t i = 0; i < len_arr; i++)
	{
		fwrite(&new_arr[i], sizeof(SONG), 1, file);
	}
	fclose(file);
	cout << "!!! Song is deleted from the list !!!" << endl;
}

void showSongText(SONG* arr, size_t len_arr, int& no_line){
	size_t open_pos;
	cout << "---Showing song's text---" << "\nType the song's No you want show (1 to " << len_arr << "): ";
	cin >> open_pos;
	cin.ignore();

	if (open_pos < 1 || open_pos > len_arr) {
		cout << "***Invalid number!***\n";
		return;
	}

	FILE* file;
	if ((fopen_s(&file, arr[open_pos - 1].path, "r")) != NULL) {		//відкриваємо обранний .txt файл
		cout << "***The list could not be readed***"<<endl;
		return;
	}
	cout << "\"" << arr[open_pos - 1].name << " \"" << arr[open_pos-1].author << endl;
	no_line = 1;
	char buff[BUFF_SIZE];
	while (fgets(buff, BUFF_SIZE, file) != NULL) {		//переписуємо по строчці з файлу у консоль
		cout << no_line << "\t" << buff;
		no_line++;
	}
	fclose(file);
}

void editSongText(SONG*& arr, size_t len_arr)
{
	int len_song;
	showSongText(arr, len_arr, len_song);
	size_t edit_ind_file;
	cout << "---Editing song's text---" << "\nType the song's No you want edit (1 to " << len_arr << "): ";
	cin >> edit_ind_file;

	if (edit_ind_file < 1 || edit_ind_file > len_arr) {
		cout << "***Invalid number!***\n";
		return;
	}

	FILE* in, *out;
	if ((fopen_s(&in, arr[edit_ind_file-1].path, "r")) != NULL) {		
		cout << "***The list could not be readed***"<<endl;
		return;
	}
	char new_path[] = "songs_txt/temp.txt";
	if ((fopen_s(&out, new_path, "w")) != NULL) {
		cout << "***The list could not be readed***";
		return;
	} 

	size_t edit_pos;
	cout << "Type the No of line you want to edit (1 to "<<len_song<<"): ";
	cin >> edit_pos;
	if (edit_pos < 1 || edit_pos > len_song) {
		cout << "***Invalid number!***\n";
		return;
	}

	char buff[BUFF_SIZE];
	for (size_t i = 0; i < edit_pos-1; i++)		//edit_pos-1
	{
		fgets(buff, BUFF_SIZE, in);
		fputs(buff, out);
	}

	char new_buff[BUFF_SIZE];
	cout << "Type edited line: ";
	cin.ignore();
	cin.getline(new_buff, BUFF_SIZE);			//edit_pos
	fputs(new_buff, out);
	fputs("\n", out);

	fgets(buff, BUFF_SIZE, in);
	for (size_t i = edit_pos+1; i < len_song; i++)		//edit_pos+1
	{
		fgets(buff, BUFF_SIZE, in);
		fputs(buff, out);
	}

	fclose(in);
	fclose(out);

	remove(arr[edit_ind_file-1].path);
	rename(new_path, arr[edit_ind_file - 1].path);
	cout << "!!! Song is edited  !!!" << endl;
}

void searchByAuthor(SONG* arr, size_t len_arr)
{
	cout << "---Searching by Author---";
	char search[SIZE];
	int no_song = 0;
	cout << "Type the author you want to search: ";
	cin.getline(search, SIZE);

	for (size_t i = 0; i < len_arr; i++)
	{
		if (strcmp(search, arr[i].author) == 0) {
			cout << ++no_song << "\t" <<"\" "<< arr[i].name << " \"   " << arr[i].year << endl;
		}
	}
}

void searchByWord(SONG* arr, size_t len_arr)
{
	cout << "---Searching by WORD---\n";
	char search[BUFF_SIZE];
	cout << "Type word or phrase you want to find: ";
	cin.ignore();
	cin.getline(search, BUFF_SIZE);
	for (size_t i = 0; i < len_arr; i++)
	{
		FILE* file;
		if ((fopen_s(&file, arr[i].path, "r")) != NULL) {
			cout << "***Song's text file could not be readed***"<<endl;
			return;
		}
		
		bool find = false;
		char buff[BUFF_SIZE];
		while (fgets(buff, BUFF_SIZE, file) != NULL) {
			if (strstr(buff, search) != NULL) {
				find = true;
				break;
			}
		}

		if (find) {
			cout << "Song No" << i+1 << "\t\" " << arr[i].name << " \" - " << arr[i].author << "   " << arr[i].year << endl;
		}
		fclose(file);
	}
}

void showSongList(SONG* arr, size_t len_arr)
{
	cout << "---Song List---\n";
	for (size_t i = 0; i < len_arr; i++)
	{
	    cout << "Song No" << i + 1 << "\t";
	    cout << "\" " << arr[i].name << " \"  by ";
	    cout << arr[i].author;
	    cout << " in " << arr[i].year << endl;
		cout << "Path -  \" " << arr[i].path << " \"" << endl;
	}
}
	