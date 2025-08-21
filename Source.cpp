#include"myList.h"
#include"myQueue.h"
#include"myStack.h"
#include"myTree.h"
#include"heap.h"
#include<iostream>
#include<fstream>
#include<string>
#include<sstream>

using namespace std;

myDLL<song*> songList;
BST songTree;
MaxHeap songHeap(500);
myStack<song*> recentStack(500);
myQueue<song*> playQueue(500);

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause()
{
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
    clearScreen();
}

void getdatafromfile(const string& filename)
{
    ifstream file(filename);
    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string name, lengthStr;
        float length;

        getline(ss, name, ',');
        getline(ss, lengthStr, ',');

        length = atof(lengthStr.c_str());

        song* s = new song{ name, length, 0, nullptr, nullptr, nullptr, nullptr };
        songList.insertAtTail(s);
        songTree.insert(s);
        songHeap.insert(s);
    }
}

void playByName()
{
    string name;
    cout << "Enter song name: ";
    cin.ignore();
    getline(cin, name);

    song* s = songTree.search(name);
    if (s)
    {
        cout << "Now Playing: " << s->name << " (" << s->length << " mins)\n";
        s->count++;
        songHeap.buildHeap();
        recentStack.push(s);
        playQueue.enqueue(s);

        while (true)
        {
            cout << "\nN to Play Next Song\nP to Play Previous Song\nB to Back to Menu\nEnter choice: ";
            string subChoice;
            cin >> subChoice;

            if (subChoice == "n" || subChoice == "N")
            {
                song* next = songList.getNextSong(s->name);
                if (next)
                {
                    s = next;
                    cout << "Now Playing: " << s->name << " (" << s->length << " mins)\n";
                    s->count++;
                    songHeap.buildHeap();
                    recentStack.push(s);
                    playQueue.enqueue(s);
                }
                else
                {
                    cout << "No next song available.\n";
                }
            }
            else if (subChoice == "y" || subChoice == "Y")
            {
                song* prev = songList.getPrevSong(s->name);
                if (prev)
                {
                    s = prev;
                    cout << "Now Playing: " << s->name << " (" << s->length << " mins)\n";
                    s->count++;
                    songHeap.buildHeap();
                    recentStack.push(s);
                    playQueue.enqueue(s);
                }
                else
                {
                    cout << "No previous song available.\n";
                }
            }
            else if (subChoice == "B" || subChoice == "b")
            {
                break;
            }
            else
            {
                cout << "Invalid choice.\n";
            }
        }
    }
    else
    {
        cout << "Song not found.\n";
    }

    pause();
}

void shufflePlay()
{
    int index = rand() % songList.getSize();
    song* s = songList.getAt(index);

    if (s)
    {
        cout << "Shuffle Playing: " << s->name << " (" << s->length << " mins)\n";
        s->count++;
        songHeap.buildHeap();
        recentStack.push(s);
        playQueue.enqueue(s);
    }
    else
    {
        cout << "Could not shuffle play.\n";
    }
    pause();
}

void repeatSong()
{
    if (!recentStack.isEmpty())
    {
        song* s = recentStack.top();
        cout << "Repeating: " << s->name << " (" << s->length << " mins)\n";
        s->count++;
        songHeap.buildHeap();
        recentStack.push(s);
        playQueue.enqueue(s);
    }
    else
    {
        cout << "No recent song to repeat.\n";
    }
    pause();
}

void deleteSong()
{
    string name;
    cout << "Enter song name to delete: ";
    cin.ignore();
    getline(cin, name);

    bool success = songList.deleteValue(name);
    if (success)
    {
        cout << "Song deleted from library.\n";
    }
    else
    {
        cout << "Song not found.\n";
    }
    pause();
}

void showRecent()
{
    cout << "\nRecently Played Songs:\n";
    recentStack.display();
    pause();
}

void mostPlayed()
{
    song* s = songHeap.getMax();
    if (s)
    {
        cout << "Most Played Song: " << s->name << " (" << s->count << " plays)\n";
    }
    else
    {
        cout << "No songs played yet.\n";
    }
    pause();
}

void showMenu()
{
    cout << "\nMUSIC PLAYER MENU\n";
    cout << "1. Play by Song Name\n";
    cout << "2. Shuffle Play\n";
    cout << "3. Repeat Last Song\n";
    cout << "4. Delete a Song\n";
    cout << "5. View Recent Plays\n";
    cout << "6. View Most Played Song\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

int num;

void showSongs(int count)
{
    cout << "\nAvailable Songs:\n";
    for (int i = 0; i < count && i < songList.getSize(); i++)
    {
        song* s = songList.getAt(i);
        if (s)
        {
            cout << i + 1 << ". " << s->name << " (" << s->length << " mins, " << s->count << " plays)\n";
        }
    }
}

int main()
{
    getdatafromfile("songs.csv");
    clearScreen();

    cout << "How many songs do you want to display? ";
    cin >> num;

    clearScreen();
    showSongs(num);

    int choice;
    while (true)
    {
        showMenu();
        cin >> choice;

        if (choice == 1)
        {
            playByName();
            showSongs(num);
        }
        else if (choice == 2)
        {
            shufflePlay();
            showSongs(num);
        }
        else if (choice == 3)
        {
            repeatSong();
            showSongs(num);
        }
        else if (choice == 4)
        {
            deleteSong();
            showSongs(num);
        }
        else if (choice == 5)
        {
            showRecent();
            showSongs(num);
        }
        else if (choice == 6)
        {
            mostPlayed();
            showSongs(num);
        }
        else if (choice == 7)
        {
            cout << "Exiting Music Player.\n";
            return 0;
        }
        else
        {
            cout << "Invalid choice.\n";
            pause();
            showSongs(num);
        }
    }

    return 0;
}
