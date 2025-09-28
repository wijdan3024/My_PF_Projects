#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <cstdio> // Include this header for remove function

using namespace std;

string playerName1, playerName2;
const int ROWS = 6;
const int COLS = 7;
char board[ROWS][COLS];

// ANSI color codes for text colors
#define RESET   "\033[0m"
#define RED     "\033[31m"      /* Red */
#define GREEN   "\033[32m"      /* Green */
#define YELLOW  "\033[33m"      /* Yellow */
#define BLUE    "\033[34m"      /* Blue */
#define MAGENTA "\033[35m"      /* Magenta */
#define CYAN    "\033[36m"      /* Cyan */
#define WHITE   "\033[37m"      /* White */

void deleteFile(const char* filename) 
{
    if (remove(filename) != 0)
    {
        cout << "Error deleting the file!" << endl;
    }
}

// Function to save game records to a file
void saveGameRecord(string winnerName, int turns) 
{
    ofstream outputFile("game_records.txt", ios::app); // Open the file in append mode
    if (outputFile.is_open()) 
    {
        outputFile << "Winner: " << winnerName << ", Turns: " << turns << endl;
        outputFile.close();
    }
    else {
        cout << "Unable to open the file for writing!" << endl;
    }
}

// Function to display game records from the file
void displayGameRecords()
{
    ifstream inputFile("game_records.txt");
    if (inputFile.is_open()) 
    {
        string record;
        cout << "Game Records:\n\n";
        while (getline(inputFile, record))
        {
            cout << record << endl;
        }
        inputFile.close();
    }
    else
    {
        cout << "Unable to open the file for reading!" << endl;
    }
}

int dropPiece(char player, int col)
{
    if (col < 1 || col > COLS)
    {
        return -2;
    }
    int count = 0;
    col--; // Adjust for array indexing
    for (int i = ROWS - 1; i >= 0; i--) // I'm checking whether a column is already fill or not 
    {
        if (board[i][col] != '-' && (board[i][col] == 'R' || board[i][col] == 'B'))

            count++;
    }
    if (count == 6)     
        return -3; // If the column is full, return -1 indicating an invalid move

    for (int i = ROWS - 1; i >= 0; i--)
    {
        if (board[i][col] == '-')
        {
            board[i][col] = player;


            return i; // Return the row index where the piece was placed
        }
    }

    return -1; // This line should not be reached under normal circumstances
}

void name(int n) 
{
    if (n == 1)
    {
        cout << playerName1;
    }
    else if (n == 0)
    {
        cout << playerName2;
    }
}

bool isFull() 
{
    for (int i = 0; i < ROWS; i++) 
    {
        for (int j = 0; j < COLS; j++) 
        {
            if (board[i][j] == '-') 
            {
                return false;
            }
        }
    }
    return true;
}

bool checkWinner(char player) 
{
    // Check horizontal
    for (int i = 0; i < ROWS; i++) 
    {
        int count = 0;
        for (int j = 0; j < COLS; j++)
        {
            if (board[i][j] == player) 
            {
                count++;
                if (count == 4) 
                {
                    return true;
                }
            }
            else 
            {
                count = 0;
            }
        }
    }

    // Check vertical
    for (int j = 0; j < COLS; j++) 
    {
        int count = 0;
        for (int i = 0; i < ROWS; i++) 
        {
            if (board[i][j] == player)
            {
                count++;
                if (count == 4)
                {
                    return true;
                }
            }
            else
            {
                count = 0;
            }
        }
    }

    // Check diagonal (forward)
    for (int i = 0; i < ROWS - 3; i++) 
    {
        for (int j = 0; j < COLS - 3; j++) 
        {
            int count = 0;
            for (int k = 0; k < 4; k++) 
            {
                if (board[i + k][j + k] == player)
                {
                    count++;
                    if (count == 4)
                    {
                        return true;
                    }
                }
                else
                {
                    count = 0;
                }
            }
        }
    }

    // Check diagonal (backward)
    for (int i = 0; i < ROWS - 3; i++) 
    {
        for (int j = 3; j < COLS; j++)
        {
            int count = 0;
            for (int k = 0; k < 4; k++)
            {
                if (board[i + k][j - k] == player)
                {
                    count++;
                    if (count == 4)
                    {
                        return true;
                    }
                }
                else 
                {
                    count = 0;
                }
            }
        }
    }

    return false;
}

// Function to display the game board
void displayBoard()
{
    cout << setw(2)<<"--------------------------" << endl;
    for (int i = 0; i < ROWS; i++)
    {
        cout << setw(2) << "|| ";
        for (int j = 0; j < COLS; j++)
        {
            if (board[i][j] == 'B')
            {
                cout << BLUE << setw(2) << board[i][j] << " " << WHITE;
            }
            else if (board[i][j] == 'R')
            {
                cout << RED << setw(2) << board[i][j] << " " << WHITE;
            }
            else
                cout << setw(2) << board[i][j] << " ";
        }
        cout << setw(2) << "||" << endl;
    }
    cout << setw(2)<< "--------------------------" << endl;
    cout << "    1  2  3  4  5  6  7 " << endl; // Column numbers

}
void displayGameTitle(string playerName1, string playerName2)
{
    system("cls");
    cout << "                                       << Welcome to " << RED << "C" << GREEN << "O" << YELLOW << "N" << BLUE << "N" << MAGENTA << "E" << CYAN << "C" << WHITE << "T" << RESET << "4" << " Game  >>" << endl;
    cout << "Player '1' = " << playerName1 << endl;
    cout << "Player '2' = " << playerName2 << endl;

}
int main()
{ 
    while (1)
    {

        int i = 1;
        cout << "                                       << Welcome to " << RED << "C" << GREEN << "O" << YELLOW << "N" << BLUE << "N" << MAGENTA << "E" << CYAN << "C" << WHITE << "T" << RESET << "4" << " Game  >>" << endl;
        cout << "Enter '1' to start the game ('0' to exit): "; 
        int start;
        cin >> start;
        cout << endl;

        if (start != 1)
        {
            cout << "Thank you for playing!" << endl;
            cout << "Exciting Game!" << endl;
            deleteFile("game_records.txt"); // if user want to excit program we will just delete game_record file
            return 0; // Exit the game
        }
        else
        {
            // Initialize the board with empty cells
            for (int i = 0; i < ROWS; i++)
            {
                for (int j = 0; j < COLS; j++)
                {
                    board[i][j] = '-';
                }
            }

            cout << "Enter name of player '1': ";
            cin >> playerName1;
            cout << "Enter name of player '2': ";
            cin >> playerName2;
            cout << "                                << Let's flip a coin to decide who goes first! >>" << endl;
            bool gameFinished = false;
            char currentPlayer = '0';
            srand(time(0));
            int coin = rand() % 2;   // Generating a random number either 0 or 1
            cout << "  Coin = " << coin << std::endl;
            char colour;
            if (coin == 1)  
            {
                while (1)
                {
                    name(coin);
                    cout << " goes first!" << endl; cout << endl;
                    name(coin);
                    cout << " Please select/choose a color: " << endl;
                    cout << BLUE << "1.Blue(Press B) \t\t" << RED << "2.Red(Press R)" << RESET << endl;

                    cout << "Enter:";
                    cin >> colour;
                    if (colour == 'B' || colour == 'b')
                    {
                        currentPlayer = 'B';
                        break;
                    }
                    else if (colour == 'R' || colour == 'r')
                    {
                        currentPlayer = 'R';
                        break;
                    }
                    else { continue; }
                }
            }
            else if (coin == 0)
            {
                while (1)
                {
                    name(coin);
                    cout << " goes first!" << endl; cout << endl;
                    name(coin);
                    cout << " Please select/choose a color: " << endl;
                    cout << BLUE << "1.Blue(Press B) \t\t" << RED << "2.Red(Press R)" << RESET << endl;
                    cout << "Enter:";
                    cin >> colour;
                    if (colour == 'B' || colour == 'b')
                    {
                        currentPlayer = 'B';
                        break;
                    }
                    else if (colour == 'R' || colour == 'r')
                    {
                        currentPlayer = 'R';
                        break;
                    }
                    else { continue; }
                }
            }
            while (!gameFinished)
            {
                // Display board and get user input for dropping a piece
                if (i != 1)
                {
                    displayGameTitle(playerName1, playerName2);
                }

                displayBoard();
                int column;
                cout << "Player ";
                if (currentPlayer == 'R')
                {
                    cout << RED << '\'' << currentPlayer << '\'' << RESET; // Print 'R' in red
                }
                else
                {
                    cout << BLUE << '\'' << currentPlayer << '\'' << RESET; // Print 'B' in blue
                }
                cout << " choose a column (1-7): ";
                cin >> column;

                int row = dropPiece(currentPlayer, column);


                if (row == -2)  // For Error handling
                {
                    cout << "\n\nInvalid column number. Please choose a column between 1 and 7. Press '1' to continue." << endl;
                    cout << "Enter:";
                    int Retry;
                    if (cin >> Retry)
                        continue; // Invalid column, try again
                    else
                        continue;
                }
                if (row == -3) // For Error handling
                {
                    cout << "\nColumn is full. Please choose another column!s Enter '1' to continue" << endl;
                    cout << "Enter:";
                    int Retry;
                    if (cin >> Retry)
                        continue; // Invalid column, try again
                    else
                        continue;
                }


                if (checkWinner(currentPlayer))
                {
                    displayBoard();
                    cout << "\t\t\t\t\t<< " << RED << "C" << GREEN << "O" << YELLOW << "N" << BLUE << "G" << MAGENTA << "R" << CYAN << "A" << WHITE << "T" << RESET << "U" RED << "L" << GREEN << "A" << YELLOW << "T" << BLUE << "I" << MAGENTA << "N" << CYAN << "S!" << WHITE << " >>" << endl;
                    if (currentPlayer == 'R')
                        cout << "\t\t\t\t\t  Player \'" << RED << currentPlayer << RESET << "\' wins!" << endl;
                    else
                        cout << "\t\t\t\t\t  Player \'" << BLUE << currentPlayer << RESET << "\' wins!" << endl;
                    // After determining the winner, save the game record
                    saveGameRecord((currentPlayer == 'R') ? playerName1 : playerName2, i);
                    gameFinished = true;
                }
                else if (isFull())
                {
                    displayBoard();
                    cout << "                                         It's a draw!" << endl;
                    // After a draw, save the game record
                    saveGameRecord("Draw", i);
                    gameFinished = true;
                }
                else
                {
                    if (currentPlayer == 'R')
                    {
                        currentPlayer = 'B'; // Switch players
                    }

                    else if (currentPlayer == 'B')
                    {
                        displayGameTitle(playerName1, playerName2);
                        currentPlayer = 'R';  // Switch players
                    }
                }
                i++;
            }
        }
        displayGameRecords();
    }
   
}
