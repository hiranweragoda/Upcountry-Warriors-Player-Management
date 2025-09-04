#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const int MAX_PLAYERS = 100;
const int MAX_TEAMS = 10;
const int MAX_TEAM_PLAYERS = 50;
const int MAX_PLAYER_TEAMS = 2;

// Define a struct to hold player information
struct Player {
    int regNumber;
    string firstName;
    string lastName;
    string dob;
    int runsScored;
    string teams[MAX_PLAYER_TEAMS];
    int teamCount;
};

// Define a struct to hold team information
struct Team {
    string name;
    Player players[MAX_TEAM_PLAYERS];
    int playerCount;
};

// Function prototypes
void displayMenu();
void displayPlayers(const Player players[], int playerCount);
void addPlayer(Player players[], int& playerCount, const Team teams[], int teamCount);
void removePlayer(Player players[], int& playerCount);
void manageTeams(Player players[], int playerCount, Team teams[], int& teamCount);
void searchPlayers(const Player players[], int playerCount);
void login();
void logout();
void viewTeamDetails(const Team teams[], int teamCount);
void saveData(const Player players[], int playerCount, const Team teams[], int teamCount);


const string USERNAME = "admin";
const string PASSWORD = "password";

int main() {
    Player players[MAX_PLAYERS];
    int playerCount = 0;
    Team teams[MAX_TEAMS];
    int teamCount = 0;

    login();

    int choice;
    do {
        displayMenu();
        cin >> choice;
        switch (choice) {
            case 1:
                displayPlayers(players, playerCount);
                break;
            case 2:
                addPlayer(players, playerCount, teams, teamCount);
                saveData(players, playerCount, teams, teamCount);
                break;
            case 3:
                removePlayer(players, playerCount);
                saveData(players, playerCount, teams, teamCount);
                break;
            case 4:
                manageTeams(players, playerCount, teams, teamCount);
                saveData(players, playerCount, teams, teamCount);
                break;
            case 5:
                searchPlayers(players, playerCount);
                break;
            case 6:
                viewTeamDetails(teams, teamCount);
                break;
            case 7:
                cout << "Logging out...\n";
                logout();
                login();
                break;
            case 8:
                cout << "Exiting the system...\n";
                saveData(players, playerCount, teams, teamCount);
                return 0;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    } while (true);

    return 0;
}

// Function definitions
void displayMenu() {
    cout << "\nMain Menu\n";
    cout << "1. Display Players Information\n";
    cout << "2. Add New Player\n";
    cout << "3. Remove Player\n";
    cout << "4. Manage Teams\n";
    cout << "5. Search Players\n";
    cout << "6. View Team Details\n";
    cout << "7. Logout\n";
    cout << "8. Exit\n";
    cout << "Enter your choice: ";
}

void displayPlayers(const Player players[], int playerCount) {
    cout << "\nPlayers Information\n";
    cout << "==============================\n";
    cout << "Reg No. | First Name | Last Name | DOB       | Runs Scored | Teams\n";
    cout << "==============================\n";
    for (int i = 0; i < playerCount; ++i) {
        const Player& player = players[i];
        cout << player.regNumber << " | "
             << player.firstName << " | "
             << player.lastName << " | "
             << player.dob << " | "
             << player.runsScored << " | ";
        for (int j = 0; j < player.teamCount; ++j) {
            cout << player.teams[j];
            if (j < player.teamCount - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

void addPlayer(Player players[], int& playerCount, const Team teams[], int teamCount) {
    if (playerCount >= MAX_PLAYERS) {
        cout << "Maximum number of players reached.\n";
        return;
    }

    Player newPlayer;
    newPlayer.teamCount = 0;
    bool validInput = false;

    while (!validInput) {
        cout << "\nEnter Player Details:\n";
        cout << "Registration Number: ";
        cin >> newPlayer.regNumber;
        cout << "First Name: ";
        cin.ignore(); 
        getline(cin, newPlayer.firstName); 
        cout << "Last Name: ";
        getline(cin, newPlayer.lastName);
        cout << "Date of Birth (YYYY-MM-DD): ";
        cin >> newPlayer.dob;
        cout << "Runs Scored: ";
        cin >> newPlayer.runsScored;

        if (newPlayer.firstName.empty() || newPlayer.lastName.empty()) {
            cout << "Invalid player details. First Name and Last Name cannot be empty.\n";
            continue;
        }

        int teamCountInput;
        cout << "Number of teams (max 2): ";
        cin >> teamCountInput;
        teamCountInput = min(teamCountInput, 2);
        
        for (int i = 0; i < teamCountInput; ++i) {
            cout << "Team " << i + 1 << ": ";
            cin >> newPlayer.teams[i];
            bool teamExists = false;
            for (int j = 0; j < teamCount; ++j) {
                if (teams[j].name == newPlayer.teams[i]) {
                    teamExists = true;
                    break;
                }
            }
            if (!teamExists) {
                cout << "Team " << newPlayer.teams[i] << " does not exist. Please add the team first.\n";
                continue;
            }
        }
        newPlayer.teamCount = teamCountInput;

        validInput = true;
    }

    players[playerCount++] = newPlayer;
    cout << "Player added successfully!\n";
}

void removePlayer(Player players[], int& playerCount) {
    if (playerCount == 0) {
        cout << "No players to remove.\n";
        return;
    }

    int regNumber;
    cout << "Enter the registration number of the player to remove: ";
    cin >> regNumber;

    int indexToRemove = -1;
    for (int i = 0; i < playerCount; ++i) {
        if (players[i].regNumber == regNumber) {
            indexToRemove = i;
            break;
        }
    }

    if (indexToRemove == -1) {
        cout << "Player with registration number " << regNumber << " not found.\n";
        return;
    }

    
    for (int i = indexToRemove; i < playerCount - 1; ++i) {
        players[i] = players[i + 1];
    }

    --playerCount;
    cout << "Player removed successfully!\n";
}

void manageTeams(Player players[], int playerCount, Team teams[], int& teamCount) {
    int choice;
    do {
        cout << "\nTeam Management Menu\n";
        cout << "1. Add Player to Team\n";
        cout << "2. Remove Player from Team\n";
        cout << "3. Create New Team\n";
        cout << "4. Remove Team\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int playerRegNumber;
                string teamName;
                cout << "Enter player's registration number: ";
                cin >> playerRegNumber;
                cout << "Enter team name: ";
                cin >> teamName;
                Player* playerPtr = nullptr;
                for (int i = 0; i < playerCount; ++i) {
                    if (players[i].regNumber == playerRegNumber) {
                        playerPtr = &players[i];
                        break;
                    }
                }
                if (playerPtr) {
                    Team* teamPtr = nullptr;
                    for (int i = 0; i < teamCount; ++i) {
                        if (teams[i].name == teamName) {
                            teamPtr = &teams[i];
                            break;
                        }
                    }
                    if (teamPtr) {
                        if (teamPtr->playerCount < MAX_TEAM_PLAYERS) {
                            teamPtr->players[teamPtr->playerCount++] = *playerPtr;
                            cout << "Player added to team successfully!\n";
                        } else {
                            cout << "Team is full!\n";
                        }
                    } else {
                        cout << "Team not found!\n";
                    }
                } else {
                    cout << "Player not found!\n";
                }
                break;
            }
            case 2: {
                int playerRegNumber;
                string teamName;
                cout << "Enter player's registration number: ";
                cin >> playerRegNumber;
                cout << "Enter team name: ";
                cin >> teamName;
                Team* teamPtr = nullptr;
                for (int i = 0; i < teamCount; ++i) {
                    if (teams[i].name == teamName) {
                        teamPtr = &teams[i];
                        break;
                    }
                }
                if (teamPtr) {
                    bool playerFound = false;
                    for (int i = 0; i < teamPtr->playerCount; ++i) {
                        if (teamPtr->players[i].regNumber == playerRegNumber) {
                            for (int j = i; j < teamPtr->playerCount - 1; ++j) {
                                teamPtr->players[j] = teamPtr->players[j + 1];
                            }
                            --teamPtr->playerCount;
                            playerFound = true;
                            cout << "Player removed from team successfully!\n";
                            break;
                        }
                    }
                    if (!playerFound) {
                        cout << "Player not found in the team!\n";
                    }
                } else {
                    cout << "Team not found!\n";
                }
                break;
            }
            case 3: {
                if (teamCount >= MAX_TEAMS) {
                    cout << "Maximum number of teams reached.\n";
                    break;
                }
                string newTeamName;
                cout << "Enter name for the new team: ";
                cin >> newTeamName;
                bool existingTeam = false;
                for (int i = 0; i < teamCount; ++i) {
                    if (teams[i].name == newTeamName) {
                        existingTeam = true;
                        break;
                    }
                }
                if (!existingTeam) {
                    Team newTeam;
                    newTeam.name = newTeamName;
                    newTeam.playerCount = 0;
                    teams[teamCount++] = newTeam;
                    cout << "New team created successfully!\n";
                } else {
                    cout << "Team with the same name already exists!\n";
                }
                break;
            }
            case 4: {
                string teamName;
                cout << "Enter the name of the team to remove: ";
                cin >> teamName;
                bool teamFound = false;
                for (int i = 0; i < teamCount; ++i) {
                    if (teams[i].name == teamName) {
                        for (int j = i; j < teamCount - 1; ++j) {
                            teams[j] = teams[j + 1];
                        }
                        --teamCount;
                        teamFound = true;
                        cout << "Team removed successfully!\n";
                        break;
                    }
                }
                if (!teamFound) {
                    cout << "Team not found!\n";
                }
                break;
            }
            case 5:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 5);
}

void searchPlayers(const Player players[], int playerCount) {
    int regNumber;
    cout << "Enter player registration number to search: ";
    cin >> regNumber;
    bool found = false;
    for (int i = 0; i < playerCount; ++i) {
        if (players[i].regNumber == regNumber) {
            const Player& player = players[i];
            cout << "Player Found:\n";
            cout << "==============================\n";
            cout << "Reg No. | First Name | Last Name | DOB       | Runs Scored | Teams\n";
            cout << "==============================\n";
            cout << player.regNumber << " | "
                 << player.firstName << " | "
                 << player.lastName << " | "
                 << player.dob << " | "
                 << player.runsScored << " | ";
            for (int j = 0; j < player.teamCount; ++j) {
                cout << player.teams[j];
                if (j < player.teamCount - 1) {
                    cout << ", ";
                }
            }
            cout << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Player with registration number " << regNumber << " not found.\n";
    }
}

void viewTeamDetails(const Team teams[], int teamCount) {
    cout << "\nTeam Details\n";
    cout << "==============================\n";
    for (int i = 0; i < teamCount; ++i) {
        const Team& team = teams[i];
        cout << "Team Name: " << team.name << endl;
        cout << "Players:\n";
        for (int j = 0; j < team.playerCount; ++j) {
            const Player& player = team.players[j];
            cout << "   " << player.firstName << " " << player.lastName << endl;
        }
        cout << "==============================\n";
    }
}

void saveData(const Player players[], int playerCount, const Team teams[], int teamCount) {
    ofstream playerFile("players.txt");
    for (int i = 0; i < playerCount; ++i) {
        const Player& player = players[i];
        playerFile << player.regNumber << "\n" << player.firstName << "\n" << player.lastName << "\n"
                   << player.dob << "\n" << player.runsScored << "\n";
        for (int j = 0; j < player.teamCount; ++j) {
            playerFile << player.teams[j] << "\n";
        }
        playerFile << "ENDPLAYER\n";
    }
    playerFile.close();

    ofstream teamFile("teams.txt");
    for (int i = 0; i < teamCount; ++i) {
        const Team& team = teams[i];
        teamFile << team.name << "\n";
        for (int j = 0; j < team.playerCount; ++j) {
            teamFile << team.players[j].regNumber << "\n";
        }
        teamFile << "ENDTEAM\n";
    }
    teamFile.close();
}

void login() {
    string username, password;
    do {
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;
        if (username == USERNAME && password == PASSWORD) {
            cout << "Login successful!\n";
            return;
        } else {
            cout << "Invalid username or password. Please try again.\n";
        }
    } while (true);
}

void logout() {
    cout << "Logged out successfully.\n";
}
