#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Base class representing a person
class Person {
protected:
    string firstName;
    string lastName;
    string dob;

public:
    Person(string fName = "", string lName = "", string d = "")
        : firstName(fName), lastName(lName), dob(d) {}

    virtual ~Person() {}

    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }
    string getFullName() const { return firstName + " " + lastName; }
    string getDOB() const { return dob; }

    void setFirstName(const string& fName) { firstName = fName; }
    void setLastName(const string& lName) { lastName = lName; }
    void setDOB(const string& d) { dob = d; }

    virtual void displayDetails() const = 0;
    virtual string getRole() const = 0;
};

// Player class with match statistics and profile management
class Player : public Person {
private:
    int regNumber;
    string playerRole;
    int matchesPlayed;
    int runsScored;
    int wicketsTaken;
    vector<string> assignedTeams;

public:
    Player(int reg = 0, string fName = "", string lName = "", string d = "", 
           string role = "All-Rounder", int matches = 0, int runs = 0, int wickets = 0)
        : Person(fName, lName, d), regNumber(reg), playerRole(role), 
          matchesPlayed(matches), runsScored(runs), wicketsTaken(wickets) {}

    virtual ~Player() override {}

    int getRegNumber() const { return regNumber; }
    void setRegNumber(int reg) { regNumber = reg; }

    string getPlayerRole() const { return playerRole; }
    void setPlayerRole(const string& role) { playerRole = role; }

    int getMatchesPlayed() const { return matchesPlayed; }
    void setMatchesPlayed(int matches) { matchesPlayed = matches; }

    int getRunsScored() const { return runsScored; }
    void setRunsScored(int runs) { runsScored = runs; }

    int getWicketsTaken() const { return wicketsTaken; }
    void setWicketsTaken(int wickets) { wicketsTaken = wickets; }

    const vector<string>& getAssignedTeams() const { return assignedTeams; }

    void updateMatchStats(int matches, int runs, int wickets) {
        matchesPlayed += matches;
        runsScored += runs;
        wicketsTaken += wickets;
    }

    double getBattingAverage() const {
        if (matchesPlayed == 0) return 0.0;
        return static_cast<double>(runsScored) / matchesPlayed;
    }

    double getPerformanceRating() const {
        if (matchesPlayed == 0) return 0.0;
        // Rating metric based on runs, wickets, and matches
        return (runsScored * 1.0 + wicketsTaken * 20.0) / matchesPlayed;
    }

    bool assignTeam(const string& teamName) {
        if (assignedTeams.size() >= 2) {
            return false;
        }
        for (const auto& t : assignedTeams) {
            if (t == teamName) return false;
        }
        assignedTeams.push_back(teamName);
        return true;
    }

    bool removeTeam(const string& teamName) {
        auto it = find(assignedTeams.begin(), assignedTeams.end(), teamName);
        if (it != assignedTeams.end()) {
            assignedTeams.erase(it);
            return true;
        }
        return false;
    }

    void clearTeams() {
        assignedTeams.clear();
    }

    void displayDetails() const override {
        cout << left << setw(8) << regNumber << " | "
             << setw(18) << getFullName() << " | "
             << setw(13) << playerRole << " | "
             << setw(8) << matchesPlayed << " | "
             << setw(8) << runsScored << " | "
             << setw(8) << wicketsTaken << " | "
             << setw(8) << fixed << setprecision(1) << getBattingAverage() << " | ";

        if (assignedTeams.empty()) {
            cout << "None";
        } else {
            for (size_t i = 0; i < assignedTeams.size(); ++i) {
                cout << assignedTeams[i];
                if (i < assignedTeams.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }

    string getRole() const override {
        return "Player (" + playerRole + ")";
    }
};

// Represents a cricket team and calculates team performance metrics
class Team {
private:
    string teamName;
    vector<shared_ptr<Player>> members;

public:
    Team(string name = "") : teamName(name) {}

    string getName() const { return teamName; }
    void setName(const string& name) { teamName = name; }

    const vector<shared_ptr<Player>>& getMembers() const { return members; }
    size_t getMemberCount() const { return members.size(); }

    bool addPlayer(const shared_ptr<Player>& player) {
        if (!player) return false;
        for (const auto& p : members) {
            if (p->getRegNumber() == player->getRegNumber()) {
                return false;
            }
        }
        members.push_back(player);
        player->assignTeam(teamName);
        return true;
    }

    bool removePlayer(int regNumber) {
        for (auto it = members.begin(); it != members.end(); ++it) {
            if ((*it)->getRegNumber() == regNumber) {
                (*it)->removeTeam(teamName);
                members.erase(it);
                return true;
            }
        }
        return false;
    }

    // --- Team Performance Metrics Calculations ---
    int getTotalTeamRuns() const {
        int totalRuns = 0;
        for (const auto& p : members) {
            totalRuns += p->getRunsScored();
        }
        return totalRuns;
    }

    int getTotalTeamWickets() const {
        int totalWickets = 0;
        for (const auto& p : members) {
            totalWickets += p->getWicketsTaken();
        }
        return totalWickets;
    }

    double getAverageRunsPerPlayer() const {
        if (members.empty()) return 0.0;
        return static_cast<double>(getTotalTeamRuns()) / members.size();
    }

    shared_ptr<Player> getTopScorer() const {
        if (members.empty()) return nullptr;
        shared_ptr<Player> top = members[0];
        for (const auto& p : members) {
            if (p->getRunsScored() > top->getRunsScored()) {
                top = p;
            }
        }
        return top;
    }

    shared_ptr<Player> getTopWicketTaker() const {
        if (members.empty()) return nullptr;
        shared_ptr<Player> top = members[0];
        for (const auto& p : members) {
            if (p->getWicketsTaken() > top->getWicketsTaken()) {
                top = p;
            }
        }
        return top;
    }

    void displayPerformanceMetrics() const {
        cout << "\n=======================================================\n";
        cout << "  TEAM PERFORMANCE METRICS REPORT: " << teamName << "\n";
        cout << "=======================================================\n";
        cout << " Total Squad Size       : " << members.size() << " players\n";
        cout << " Cumulative Team Runs   : " << getTotalTeamRuns() << "\n";
        cout << " Cumulative Team Wickets: " << getTotalTeamWickets() << "\n";
        cout << " Squad Average Runs     : " << fixed << setprecision(2) << getAverageRunsPerPlayer() << "\n";

        auto topBatsman = getTopScorer();
        if (topBatsman) {
            cout << " Leading Run Scorer     : " << topBatsman->getFullName() 
                 << " (" << topBatsman->getRunsScored() << " runs)\n";
        }

        auto topBowler = getTopWicketTaker();
        if (topBowler) {
            cout << " Leading Wicket Taker   : " << topBowler->getFullName() 
                 << " (" << topBowler->getWicketsTaken() << " wickets)\n";
        }
        cout << "=======================================================\n";
    }

    void displayTeamInfo() const {
        cout << "\n---------------------------------------------------------------------------------\n";
        cout << " Team: " << teamName << " (Squad: " << members.size() << " players)\n";
        cout << "---------------------------------------------------------------------------------\n";
        if (members.empty()) {
            cout << "   [No players registered in this team]\n";
        } else {
            cout << left << setw(8) << "Reg No" << " | "
                 << setw(18) << "Name" << " | "
                 << setw(13) << "Role" << " | "
                 << setw(8) << "Matches" << " | "
                 << setw(8) << "Runs" << " | "
                 << setw(8) << "Wickets" << " | "
                 << setw(8) << "Avg" << endl;
            cout << "---------------------------------------------------------------------------------\n";
            for (const auto& player : members) {
                cout << left << setw(8) << player->getRegNumber() << " | "
                     << setw(18) << player->getFullName() << " | "
                     << setw(13) << player->getPlayerRole() << " | "
                     << setw(8) << player->getMatchesPlayed() << " | "
                     << setw(8) << player->getRunsScored() << " | "
                     << setw(8) << player->getWicketsTaken() << " | "
                     << setw(8) << fixed << setprecision(1) << player->getBattingAverage() << endl;
            }
        }
        cout << "---------------------------------------------------------------------------------\n";
    }
};

// Authentication module for system login
class AuthService {
private:
    string adminUser;
    string adminPass;
    bool loggedIn;

public:
    AuthService() : adminUser("admin"), adminPass("password"), loggedIn(false) {}

    bool login() {
        string u, p;
        cout << "\n============================================\n";
        cout << "      UPCOUNTRY WARRIORS - SYSTEM LOGIN     \n";
        cout << "============================================\n";
        while (true) {
            cout << "Enter Username: ";
            cin >> u;
            cout << "Enter Password: ";
            cin >> p;
            if (u == adminUser && p == adminPass) {
                loggedIn = true;
                cout << "\nLogin successful.\n";
                return true;
            } else {
                cout << "Invalid credentials. Please try again.\n\n";
            }
        }
    }

    void logout() {
        loggedIn = false;
        cout << "\nLogged out successfully.\n";
    }

    bool isAuthenticated() const { return loggedIn; }
};

// Main controller for managing players, statistics, and teams
class ClubManager {
private:
    map<int, shared_ptr<Player>> playerRegistry;
    map<string, Team> teamRegistry;
    const string PLAYER_FILE = "players.txt";
    const string TEAM_FILE = "teams.txt";

public:
    ClubManager() {
        loadDataFromFile();
    }

    ~ClubManager() {
        saveDataToFile();
    }

    void addPlayer() {
        cout << "\n--- Add New Player ---\n";
        int regNo;
        cout << "Registration Number: ";
        while (!(cin >> regNo) || regNo <= 0) {
            cout << "Invalid input. Enter a valid positive number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        if (playerRegistry.find(regNo) != playerRegistry.end()) {
            cout << "Player with Registration Number " << regNo << " already exists.\n";
            return;
        }

        cin.ignore(10000, '\n');

        string fName, lName, dob, role;
        int matches, runs, wickets;

        cout << "First Name: ";
        getline(cin, fName);
        cout << "Last Name: ";
        getline(cin, lName);
        cout << "Date of Birth (YYYY-MM-DD): ";
        getline(cin, dob);

        cout << "Role (1: Batsman, 2: Bowler, 3: All-Rounder, 4: Wicket-Keeper): ";
        int roleChoice;
        if (cin >> roleChoice) {
            switch (roleChoice) {
                case 1: role = "Batsman"; break;
                case 2: role = "Bowler"; break;
                case 3: role = "All-Rounder"; break;
                case 4: role = "Wicket-Keeper"; break;
                default: role = "All-Rounder"; break;
            }
        } else {
            role = "All-Rounder";
            cin.clear();
        }

        cout << "Matches Played: ";
        while (!(cin >> matches) || matches < 0) {
            cout << "Enter a valid non-negative number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Runs Scored: ";
        while (!(cin >> runs) || runs < 0) {
            cout << "Enter a valid non-negative number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Wickets Taken: ";
        while (!(cin >> wickets) || wickets < 0) {
            cout << "Enter a valid non-negative number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        auto newPlayer = make_shared<Player>(regNo, fName, lName, dob, role, matches, runs, wickets);
        playerRegistry[regNo] = newPlayer;

        cout << "Assign to how many teams initially? (0 - 2): ";
        int teamCount;
        cin >> teamCount;
        teamCount = min(max(teamCount, 0), 2);

        for (int i = 0; i < teamCount; ++i) {
            string tName;
            cout << "Enter Team Name " << (i + 1) << ": ";
            cin >> tName;
            if (teamRegistry.find(tName) != teamRegistry.end()) {
                teamRegistry[tName].addPlayer(newPlayer);
                cout << "Assigned to " << tName << ".\n";
            } else {
                cout << "Team '" << tName << "' not found. Create it first.\n";
            }
        }

        cout << "Player added successfully.\n";
        saveDataToFile();
    }

    void updatePlayerStatistics() {
        cout << "\n--- Update Player Match Statistics ---\n";
        if (playerRegistry.empty()) {
            cout << "No players registered in system.\n";
            return;
        }

        int regNo;
        cout << "Enter Registration Number: ";
        cin >> regNo;

        auto it = playerRegistry.find(regNo);
        if (it != playerRegistry.end()) {
            int newMatches, newRuns, newWickets;
            cout << "Updating stats for " << it->second->getFullName() << "...\n";
            cout << "Additional Matches Played: ";
            cin >> newMatches;
            cout << "Additional Runs Scored: ";
            cin >> newRuns;
            cout << "Additional Wickets Taken: ";
            cin >> newWickets;

            it->second->updateMatchStats(max(0, newMatches), max(0, newRuns), max(0, newWickets));
            cout << "Match statistics updated successfully.\n";
            saveDataToFile();
        } else {
            cout << "Player with Registration Number " << regNo << " not found.\n";
        }
    }

    void removePlayer() {
        cout << "\n--- Remove Player ---\n";
        if (playerRegistry.empty()) {
            cout << "No players in record.\n";
            return;
        }

        int regNo;
        cout << "Enter Registration Number: ";
        cin >> regNo;

        auto it = playerRegistry.find(regNo);
        if (it != playerRegistry.end()) {
            for (auto& pair : teamRegistry) {
                pair.second.removePlayer(regNo);
            }
            playerRegistry.erase(it);
            cout << "Player #" << regNo << " removed.\n";
            saveDataToFile();
        } else {
            cout << "Player not found.\n";
        }
    }

    void searchPlayer() const {
        cout << "\n--- Search Player Profile & Statistics ---\n";
        int regNo;
        cout << "Enter Registration Number: ";
        cin >> regNo;

        auto it = playerRegistry.find(regNo);
        if (it != playerRegistry.end()) {
            cout << "\nPlayer Profile Found:\n";
            printHeader();
            it->second->displayDetails();
            cout << "-------------------------------------------------------------------------------------------------\n";
            cout << "Batting Average: " << fixed << setprecision(2) << it->second->getBattingAverage() 
                 << " | Performance Rating: " << setprecision(2) << it->second->getPerformanceRating() << "\n";
            cout << "-------------------------------------------------------------------------------------------------\n";
        } else {
            cout << "Player with Registration Number " << regNo << " not found.\n";
        }
    }

    void displayAllPlayers() const {
        cout << "\n==================================== PLAYERS DIRECTORY & STATS ====================================\n";
        if (playerRegistry.empty()) {
            cout << "   [No players found]\n";
            cout << "=================================================================================================\n";
            return;
        }

        printHeader();
        for (const auto& pair : playerRegistry) {
            pair.second->displayDetails();
        }
        cout << "=================================================================================================\n";
        cout << "Total Players: " << playerRegistry.size() << endl;
    }

    void createTeam() {
        cout << "\n--- Create Team ---\n";
        string teamName;
        cout << "Enter Team Name: ";
        cin >> teamName;

        if (teamRegistry.find(teamName) != teamRegistry.end()) {
            cout << "Team '" << teamName << "' already exists.\n";
            return;
        }

        teamRegistry[teamName] = Team(teamName);
        cout << "Team '" << teamName << "' created successfully.\n";
        saveDataToFile();
    }

    void removeTeam() {
        cout << "\n--- Remove Team ---\n";
        string teamName;
        cout << "Enter Team Name: ";
        cin >> teamName;

        auto it = teamRegistry.find(teamName);
        if (it != teamRegistry.end()) {
            for (auto& p : playerRegistry) {
                p.second->removeTeam(teamName);
            }
            teamRegistry.erase(it);
            cout << "Team '" << teamName << "' removed.\n";
            saveDataToFile();
        } else {
            cout << "Team not found.\n";
        }
    }

    void addPlayerToTeam() {
        cout << "\n--- Add Player to Team ---\n";
        int regNo;
        string tName;
        cout << "Enter Player Registration Number: ";
        cin >> regNo;
        cout << "Enter Team Name: ";
        cin >> tName;

        auto pIt = playerRegistry.find(regNo);
        if (pIt == playerRegistry.end()) {
            cout << "Player not found.\n";
            return;
        }

        auto tIt = teamRegistry.find(tName);
        if (tIt == teamRegistry.end()) {
            cout << "Team not found.\n";
            return;
        }

        if (pIt->second->getAssignedTeams().size() >= 2) {
            cout << "Player has already joined the maximum limit of teams (2).\n";
            return;
        }

        if (tIt->second.addPlayer(pIt->second)) {
            cout << "Player added to '" << tName << "' successfully.\n";
            saveDataToFile();
        } else {
            cout << "Player is already a member of this team.\n";
        }
    }

    void removePlayerFromTeam() {
        cout << "\n--- Remove Player from Team ---\n";
        int regNo;
        string tName;
        cout << "Enter Player Registration Number: ";
        cin >> regNo;
        cout << "Enter Team Name: ";
        cin >> tName;

        auto tIt = teamRegistry.find(tName);
        if (tIt != teamRegistry.end()) {
            if (tIt->second.removePlayer(regNo)) {
                cout << "Player removed from '" << tName << "'.\n";
                saveDataToFile();
            } else {
                cout << "Player not found in '" << tName << "'.\n";
            }
        } else {
            cout << "Team not found.\n";
        }
    }

    void viewTeamDetails() const {
        cout << "\n--- View Team Squads & Details ---\n";
        if (teamRegistry.empty()) {
            cout << "No teams created yet.\n";
            return;
        }

        cout << "1. View Specific Team\n";
        cout << "2. View All Teams\n";
        cout << "Choice: ";
        int c;
        cin >> c;

        if (c == 1) {
            string tName;
            cout << "Enter Team Name: ";
            cin >> tName;
            auto it = teamRegistry.find(tName);
            if (it != teamRegistry.end()) {
                it->second.displayTeamInfo();
            } else {
                cout << "Team not found.\n";
            }
        } else {
            for (const auto& pair : teamRegistry) {
                pair.second.displayTeamInfo();
            }
        }
    }

    void viewTeamPerformanceMetrics() const {
        cout << "\n--- Team Performance Metrics & Analytics ---\n";
        if (teamRegistry.empty()) {
            cout << "No teams registered in system.\n";
            return;
        }

        cout << "1. Analyze Specific Team\n";
        cout << "2. Analyze All Teams\n";
        cout << "Choice: ";
        int c;
        cin >> c;

        if (c == 1) {
            string tName;
            cout << "Enter Team Name: ";
            cin >> tName;
            auto it = teamRegistry.find(tName);
            if (it != teamRegistry.end()) {
                it->second.displayPerformanceMetrics();
            } else {
                cout << "Team not found.\n";
            }
        } else {
            for (const auto& pair : teamRegistry) {
                pair.second.displayPerformanceMetrics();
            }
        }
    }

    void saveDataToFile() const {
        ofstream pFile(PLAYER_FILE);
        if (pFile.is_open()) {
            for (const auto& pair : playerRegistry) {
                const auto& p = pair.second;
                pFile << p->getRegNumber() << "\n"
                      << p->getFirstName() << "\n"
                      << p->getLastName() << "\n"
                      << p->getDOB() << "\n"
                      << p->getPlayerRole() << "\n"
                      << p->getMatchesPlayed() << "\n"
                      << p->getRunsScored() << "\n"
                      << p->getWicketsTaken() << "\n";

                const auto& teams = p->getAssignedTeams();
                pFile << teams.size() << "\n";
                for (const auto& t : teams) {
                    pFile << t << "\n";
                }
                pFile << "---ENDPLAYER---\n";
            }
            pFile.close();
        }

        ofstream tFile(TEAM_FILE);
        if (tFile.is_open()) {
            for (const auto& pair : teamRegistry) {
                const auto& team = pair.second;
                tFile << team.getName() << "\n";
                tFile << team.getMemberCount() << "\n";
                for (const auto& member : team.getMembers()) {
                    tFile << member->getRegNumber() << "\n";
                }
                tFile << "---ENDTEAM---\n";
            }
            tFile.close();
        }
    }

    void loadDataFromFile() {
        try {
            ifstream pFile(PLAYER_FILE);
            if (pFile.is_open()) {
                string line;
                while (getline(pFile, line)) {
                    if (line.empty() || line == "---ENDPLAYER---") continue;
                    try {
                        int regNo = stoi(line);
                        string fName, lName, dob, role;
                        int matches = 0, runs = 0, wickets = 0;
                        size_t teamCount = 0;

                        if (!getline(pFile, fName)) break;
                        if (!getline(pFile, lName)) break;
                        if (!getline(pFile, dob)) break;
                        if (!getline(pFile, role)) break;
                        
                        string matchesStr, runsStr, wicketsStr;
                        if (getline(pFile, matchesStr) && !matchesStr.empty() && matchesStr.find("---") == string::npos) {
                            matches = stoi(matchesStr);
                        }
                        if (getline(pFile, runsStr) && !runsStr.empty() && runsStr.find("---") == string::npos) {
                            runs = stoi(runsStr);
                        }
                        if (getline(pFile, wicketsStr) && !wicketsStr.empty() && wicketsStr.find("---") == string::npos) {
                            wickets = stoi(wicketsStr);
                        }

                        auto player = make_shared<Player>(regNo, fName, lName, dob, role, matches, runs, wickets);

                        string countStr;
                        if (getline(pFile, countStr) && !countStr.empty() && countStr.find("---") == string::npos) {
                            teamCount = stoul(countStr);
                            for (size_t i = 0; i < teamCount; ++i) {
                                string tName;
                                if (getline(pFile, tName)) {
                                    player->assignTeam(tName);
                                }
                            }
                        }

                        // Read until delimiter or next entry
                        string sep;
                        while (getline(pFile, sep)) {
                            if (sep == "---ENDPLAYER---" || sep.empty()) break;
                        }

                        playerRegistry[regNo] = player;
                    } catch (...) {
                        // Skip corrupted single player record safely
                    }
                }
                pFile.close();
            }
        } catch (...) {
            // Safe fallback if player file read fails
        }

        try {
            ifstream tFile(TEAM_FILE);
            if (tFile.is_open()) {
                string tName;
                while (getline(tFile, tName)) {
                    if (tName.empty() || tName == "---ENDTEAM---") continue;
                    try {
                        Team team(tName);

                        string countStr;
                        if (getline(tFile, countStr) && !countStr.empty() && countStr.find("---") == string::npos) {
                            size_t mCount = stoul(countStr);

                            for (size_t i = 0; i < mCount; ++i) {
                                string regStr;
                                if (getline(tFile, regStr) && !regStr.empty()) {
                                    int regNo = stoi(regStr);
                                    if (playerRegistry.find(regNo) != playerRegistry.end()) {
                                        team.addPlayer(playerRegistry[regNo]);
                                    }
                                }
                            }
                        }

                        string sep;
                        while (getline(tFile, sep)) {
                            if (sep == "---ENDTEAM---" || sep.empty()) break;
                        }

                        teamRegistry[tName] = team;
                    } catch (...) {
                        // Skip corrupted single team record safely
                    }
                }
                tFile.close();
            }
        } catch (...) {
            // Safe fallback if team file read fails
        }
    }

private:
    void printHeader() const {
        cout << left << setw(8) << "Reg No" << " | "
             << setw(18) << "Player Name" << " | "
             << setw(13) << "Role" << " | "
             << setw(8) << "Matches" << " | "
             << setw(8) << "Runs" << " | "
             << setw(8) << "Wickets" << " | "
             << setw(8) << "Avg" << " | "
             << "Teams\n";
        cout << "-------------------------------------------------------------------------------------------------\n";
    }
};

void displayMainMenu() {
    cout << "\n============================================\n";
    cout << "     UPCOUNTRY WARRIORS CRICKET CLUB        \n";
    cout << "          SPORTS MANAGEMENT SYSTEM          \n";
    cout << "============================================\n";
    cout << " 1. Display All Players & Profiles\n";
    cout << " 2. Add New Player\n";
    cout << " 3. Update Player Match Statistics\n";
    cout << " 4. Remove Player\n";
    cout << " 5. Search Player Profile & Stats\n";
    cout << " 6. Team Management (Create/Assign)\n";
    cout << " 7. View Team Squads\n";
    cout << " 8. View Team Performance Metrics\n";
    cout << " 9. Save Records to Disk\n";
    cout << " 10. Logout & Relogin\n";
    cout << " 11. Exit System\n";
    cout << "============================================\n";
    cout << "Enter choice (1-11): ";
}

void teamManagementSubmenu(ClubManager& manager) {
    int subChoice;
    do {
        cout << "\n----------- TEAM MANAGEMENT -----------\n";
        cout << " 1. Create New Team\n";
        cout << " 2. Add Player to Team\n";
        cout << " 3. Remove Player from Team\n";
        cout << " 4. Remove Team\n";
        cout << " 5. Back to Main Menu\n";
        cout << "----------------------------------------\n";
        cout << "Enter choice (1-5): ";
        
        if (!(cin >> subChoice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (subChoice) {
            case 1: manager.createTeam(); break;
            case 2: manager.addPlayerToTeam(); break;
            case 3: manager.removePlayerFromTeam(); break;
            case 4: manager.removeTeam(); break;
            case 5: break;
            default: cout << "Invalid option. Choose between 1 and 5.\n";
        }
    } while (subChoice != 5);
}

int main() {
    AuthService auth;
    ClubManager manager;

    auth.login();

    int choice;
    do {
        displayMainMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                manager.displayAllPlayers();
                break;
            case 2:
                manager.addPlayer();
                break;
            case 3:
                manager.updatePlayerStatistics();
                break;
            case 4:
                manager.removePlayer();
                break;
            case 5:
                manager.searchPlayer();
                break;
            case 6:
                teamManagementSubmenu(manager);
                break;
            case 7:
                manager.viewTeamDetails();
                break;
            case 8:
                manager.viewTeamPerformanceMetrics();
                break;
            case 9:
                manager.saveDataToFile();
                cout << "Records saved to file.\n";
                break;
            case 10:
                auth.logout();
                auth.login();
                break;
            case 11:
                cout << "\nExiting system...\n";
                manager.saveDataToFile();
                return 0;
            default:
                cout << "Invalid choice. Please select an option between 1 and 11.\n";
        }
    } while (true);

    return 0;
}
