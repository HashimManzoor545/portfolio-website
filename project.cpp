#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <limits>

using namespace std;

const int MAX_TEAMS = 8;
const int MAX_MATCHES = (MAX_TEAMS * (MAX_TEAMS - 1)) / 2; // 28 matches max

// Parallel 1D arrays for team data and statistics
string teamNames[MAX_TEAMS];
int matchesPlayed[MAX_TEAMS];
int wins[MAX_TEAMS];
int draws[MAX_TEAMS];
int losses[MAX_TEAMS];
int goalsScored[MAX_TEAMS];
int goalsConceded[MAX_TEAMS];
int points[MAX_TEAMS];

// Arrays for match fixtures and results
int matchHome[MAX_MATCHES];
int matchAway[MAX_MATCHES];
int matchHomeGoals[MAX_MATCHES];
int matchAwayGoals[MAX_MATCHES];
bool matchPlayed[MAX_MATCHES];

// 2D matrix tracking head-to-head fixture index (-1 if none)
int fixtureMatrix[MAX_TEAMS][MAX_TEAMS];

int teamCount = 0;
int matchCount = 0;

// Helper: convert string to lowercase for case-insensitive duplicate checks
string toLowerStr(const string& s) {
    string out = s;
    for (size_t i = 0; i < out.length(); i++) {
        out[i] = static_cast<char>(tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

// Helper: clear invalid cin input state
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Helper: read an integer safely within [minVal, maxVal]
int readIntRange(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            clearInputBuffer();
            return val;
        }
        cout << "Invalid input. Please enter a number between " << minVal << " and " << maxVal << ".\n";
        clearInputBuffer();
    }
}

// Helper: read a non-empty trimmed team name
string readTeamName(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        getline(cin, name);

        size_t start = name.find_first_not_of(" \t\r\n");
        size_t end = name.find_last_not_of(" \t\r\n");
        if (start == string::npos) {
            cout << "Team name cannot be empty.\n";
            continue;
        }
        name = name.substr(start, end - start + 1);
        return name;
    }
}

void initializeSystem() {
    teamCount = 0;
    matchCount = 0;
    for (int i = 0; i < MAX_TEAMS; i++) {
        teamNames[i] = "";
        matchesPlayed[i] = 0;
        wins[i] = 0;
        draws[i] = 0;
        losses[i] = 0;
        goalsScored[i] = 0;
        goalsConceded[i] = 0;
        points[i] = 0;

        for (int j = 0; j < MAX_TEAMS; j++) {
            fixtureMatrix[i][j] = -1;
        }
    }
    for (int m = 0; m < MAX_MATCHES; m++) {
        matchHome[m] = -1;
        matchAway[m] = -1;
        matchHomeGoals[m] = 0;
        matchAwayGoals[m] = 0;
        matchPlayed[m] = false;
    }
}

void displayMenu() {
    cout << "\n========================================\n";
    cout << "  FOOTBALL TOURNAMENT MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Register Teams (Up to 8)\n";
    cout << "2. Display Registered Teams\n";
    cout << "3. Generate Fixtures\n";
    cout << "4. Display Fixtures\n";
    cout << "5. Enter Match Results\n";
    cout << "6. Display Standings Table\n";
    cout << "7. Display Team Statistics\n";
    cout << "8. Declare Tournament Winner\n";
    cout << "9. Tournament Reports & Highlights\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}

void registerTeams() {
    if (teamCount >= MAX_TEAMS) {
        cout << "Maximum limit of " << MAX_TEAMS << " teams has already been reached.\n";
        return;
    }

    int remaining = MAX_TEAMS - teamCount;
    int toAdd = readIntRange(
        "How many teams do you want to register (1-" + to_string(remaining) + ")? ",
        1,
        remaining
    );

    for (int k = 0; k < toAdd; k++) {
        while (true) {
            string candidate = readTeamName("Enter name for Team #" + to_string(teamCount + 1) + ": ");
            bool duplicate = false;
            string candLower = toLowerStr(candidate);

            for (int i = 0; i < teamCount; i++) {
                if (toLowerStr(teamNames[i]) == candLower) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "Error: A team with that name already exists. Enter a unique name.\n";
            } else {
                teamNames[teamCount] = candidate;
                matchesPlayed[teamCount] = 0;
                wins[teamCount] = 0;
                draws[teamCount] = 0;
                losses[teamCount] = 0;
                goalsScored[teamCount] = 0;
                goalsConceded[teamCount] = 0;
                points[teamCount] = 0;
                teamCount++;
                break;
            }
        }
    }

    // If fixtures already existed, clear old fixtures since team roster changed
    if (matchCount > 0) {
        matchCount = 0;
        for (int i = 0; i < MAX_TEAMS; i++) {
            for (int j = 0; j < MAX_TEAMS; j++) {
                fixtureMatrix[i][j] = -1;
            }
        }
        cout << "Note: Existing fixtures were reset. Please regenerate fixtures.\n";
    }

    cout << "Team registration complete. Total registered teams: " << teamCount << "\n";
}

void displayTeams() {
    if (teamCount == 0) {
        cout << "No teams registered yet.\n";
        return;
    }

    cout << "\n--- Registered Teams (" << teamCount << "/" << MAX_TEAMS << ") ---\n";
    for (int i = 0; i < teamCount; i++) {
        cout << (i + 1) << ". " << teamNames[i] << "\n";
    }
}

void generateFixtures() {
    if (teamCount < 2) {
        cout << "At least 2 teams are required to generate fixtures.\n";
        return;
    }

    matchCount = 0;
    for (int i = 0; i < MAX_TEAMS; i++) {
        for (int j = 0; j < MAX_TEAMS; j++) {
            fixtureMatrix[i][j] = -1;
        }
    }

    // Nested loops generate all unique pairs (i, j) with i != j
    for (int i = 0; i < teamCount; i++) {
        for (int j = i + 1; j < teamCount; j++) {
            matchHome[matchCount] = i;
            matchAway[matchCount] = j;
            matchHomeGoals[matchCount] = 0;
            matchAwayGoals[matchCount] = 0;
            matchPlayed[matchCount] = false;

            fixtureMatrix[i][j] = matchCount;
            fixtureMatrix[j][i] = matchCount;
            matchCount++;
        }
    }

    cout << "Generated " << matchCount << " league matches for " << teamCount << " teams.\n";
}

void displayFixtures() {
    if (matchCount == 0) {
        cout << "No fixtures generated yet. Select option 3 first.\n";
        return;
    }

    cout << "\n--- Match Schedule & Results ---\n";
    for (int m = 0; m < matchCount; m++) {
        int h = matchHome[m];
        int a = matchAway[m];
        cout << left << setw(3) << (m + 1) << ". "
             << setw(16) << teamNames[h]
             << " vs "
             << setw(16) << teamNames[a];

        if (matchPlayed[m]) {
            cout << " | FT: " << matchHomeGoals[m] << " - " << matchAwayGoals[m] << "\n";
        } else {
            cout << " | [Upcoming]\n";
        }
    }
}

void calculatePoints() {
    for (int i = 0; i < teamCount; i++) {
        matchesPlayed[i] = 0;
        wins[i] = 0;
        draws[i] = 0;
        losses[i] = 0;
        goalsScored[i] = 0;
        goalsConceded[i] = 0;
        points[i] = 0;
    }

    for (int m = 0; m < matchCount; m++) {
        if (!matchPlayed[m]) {
            continue;
        }

        int h = matchHome[m];
        int a = matchAway[m];
        int hg = matchHomeGoals[m];
        int ag = matchAwayGoals[m];

        matchesPlayed[h]++;
        matchesPlayed[a]++;

        goalsScored[h] += hg;
        goalsConceded[h] += ag;

        goalsScored[a] += ag;
        goalsConceded[a] += hg;

        if (hg > ag) {
            wins[h]++;
            losses[a]++;
            points[h] += 3;
        } else if (ag > hg) {
            wins[a]++;
            losses[h]++;
            points[a] += 3;
        } else {
            draws[h]++;
            draws[a]++;
            points[h] += 1;
            points[a] += 1;
        }
    }
}

void enterMatchResults() {
    if (matchCount == 0) {
        cout << "No fixtures available. Generate fixtures first (Option 3).\n";
        return;
    }

    displayFixtures();
    int matchNum = readIntRange(
        "\nEnter match number to record/update result (1-" + to_string(matchCount) + "): ",
        1,
        matchCount
    );
    int idx = matchNum - 1;
    int h = matchHome[idx];
    int a = matchAway[idx];

    int hg = readIntRange("Enter goals for " + teamNames[h] + " (Home): ", 0, 99);
    int ag = readIntRange("Enter goals for " + teamNames[a] + " (Away): ", 0, 99);

    matchHomeGoals[idx] = hg;
    matchAwayGoals[idx] = ag;
    matchPlayed[idx] = true;

    calculatePoints();

    cout << "Result saved: " << teamNames[h] << " " << hg << " - " << ag << " " << teamNames[a] << " -> ";
    if (hg > ag) {
        cout << teamNames[h] << " win!\n";
    } else if (ag > hg) {
        cout << teamNames[a] << " win!\n";
    } else {
        cout << "Match drawn.\n";
    }
}

// Helper: rank team indices using Points -> Goal Difference -> Goals Scored -> Name
void getSortedTeamOrder(int order[MAX_TEAMS]) {
    for (int i = 0; i < teamCount; i++) {
        order[i] = i;
    }

    for (int i = 0; i < teamCount - 1; i++) {
        for (int j = 0; j < teamCount - i - 1; j++) {
            int idxA = order[j];
            int idxB = order[j + 1];

            int gdA = goalsScored[idxA] - goalsConceded[idxA];
            int gdB = goalsScored[idxB] - goalsConceded[idxB];

            bool swapNeeded = false;
            if (points[idxB] != points[idxA]) {
                swapNeeded = points[idxB] > points[idxA];
            } else if (gdB != gdA) {
                swapNeeded = gdB > gdA;
            } else if (goalsScored[idxB] != goalsScored[idxA]) {
                swapNeeded = goalsScored[idxB] > goalsScored[idxA];
            } else {
                swapNeeded = teamNames[idxB] < teamNames[idxA];
            }

            if (swapNeeded) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }
}

void displayStandings() {
    if (teamCount == 0) {
        cout << "No teams registered yet.\n";
        return;
    }

    calculatePoints();
    int order[MAX_TEAMS];
    getSortedTeamOrder(order);

    cout << "\n==================== TOURNAMENT STANDINGS ====================\n";
    cout << left << setw(4) << "Pos"
         << setw(18) << "Team"
         << right << setw(4) << "MP"
         << setw(4) << "W"
         << setw(4) << "D"
         << setw(4) << "L"
         << setw(5) << "GF"
         << setw(5) << "GA"
         << setw(6) << "GD"
         << setw(6) << "Pts" << "\n";
    cout << "--------------------------------------------------------------\n";

    for (int pos = 0; pos < teamCount; pos++) {
        int t = order[pos];
        int gd = goalsScored[t] - goalsConceded[t];
        string gdStr = (gd > 0 ? "+" + to_string(gd) : to_string(gd));

        cout << left << setw(4) << (pos + 1)
             << setw(18) << teamNames[t]
             << right << setw(4) << matchesPlayed[t]
             << setw(4) << wins[t]
             << setw(4) << draws[t]
             << setw(4) << losses[t]
             << setw(5) << goalsScored[t]
             << setw(5) << goalsConceded[t]
             << setw(6) << gdStr
             << setw(6) << points[t] << "\n";
    }
}

void displayTeamStats() {
    if (teamCount == 0) {
        cout << "No teams registered yet.\n";
        return;
    }

    calculatePoints();
    displayTeams();
    int choice = readIntRange("Select a team number to view stats (1-" + to_string(teamCount) + "): ", 1, teamCount);
    int idx = choice - 1;
    int gd = goalsScored[idx] - goalsConceded[idx];

    cout << "\n--- Team Statistics: " << teamNames[idx] << " ---\n";
    cout << "Matches Played : " << matchesPlayed[idx] << "\n";
    cout << "Wins           : " << wins[idx] << "\n";
    cout << "Draws          : " << draws[idx] << "\n";
    cout << "Losses         : " << losses[idx] << "\n";
    cout << "Goals Scored   : " << goalsScored[idx] << "\n";
    cout << "Goals Conceded : " << goalsConceded[idx] << "\n";
    cout << "Goal Difference: " << (gd > 0 ? "+" : "") << gd << "\n";
    cout << "Total Points   : " << points[idx] << "\n";
}

void declareWinner() {
    if (teamCount == 0) {
        cout << "No teams registered yet.\n";
        return;
    }

    calculatePoints();
    int order[MAX_TEAMS];
    getSortedTeamOrder(order);

    int champIdx = order[0];
    int gd = goalsScored[champIdx] - goalsConceded[champIdx];

    int playedCount = 0;
    for (int m = 0; m < matchCount; m++) {
        if (matchPlayed[m]) {
            playedCount++;
        }
    }

    cout << "\n========================================\n";
    if (matchCount > 0 && playedCount < matchCount) {
        cout << "CURRENT LEADER (" << playedCount << "/" << matchCount << " matches played)\n";
    } else {
        cout << "TOURNAMENT CHAMPION\n";
    }
    cout << "========================================\n";
    cout << "Team           : " << teamNames[champIdx] << "\n";
    cout << "Points         : " << points[champIdx] << "\n";
    cout << "Wins / Draws /L: " << wins[champIdx] << " / " << draws[champIdx] << " / " << losses[champIdx] << "\n";
    cout << "Goal Difference: " << (gd > 0 ? "+" : "") << gd << "\n";
}

void displayReports() {
    if (teamCount == 0) {
        cout << "No tournament data available yet.\n";
        return;
    }

    calculatePoints();

    int playedMatches = 0;
    int totalGoals = 0;
    for (int m = 0; m < matchCount; m++) {
        if (matchPlayed[m]) {
            playedMatches++;
            totalGoals += matchHomeGoals[m] + matchAwayGoals[m];
        }
    }

    int topScorerIdx = 0;
    int bestDefenceIdx = 0;
    for (int i = 1; i < teamCount; i++) {
        if (goalsScored[i] > goalsScored[topScorerIdx]) {
            topScorerIdx = i;
        }
        if (goalsConceded[i] < goalsConceded[bestDefenceIdx]) {
            bestDefenceIdx = i;
        }
    }

    cout << "\n--- Tournament Summary & Highlights ---\n";
    cout << "Registered Teams : " << teamCount << "/" << MAX_TEAMS << "\n";
    cout << "Matches Played   : " << playedMatches << "/" << matchCount << "\n";
    cout << "Total Goals      : " << totalGoals << "\n";
    cout << "Top Scoring Team : " << teamNames[topScorerIdx] << " (" << goalsScored[topScorerIdx] << " goals)\n";
    cout << "Best Defence     : " << teamNames[bestDefenceIdx] << " (" << goalsConceded[bestDefenceIdx] << " conceded)\n";

    if (teamCount >= 2) {
        cout << "\n--- Head-to-Head Lookup ---\n";
        displayTeams();
        int t1 = readIntRange("First team (1-" + to_string(teamCount) + "): ", 1, teamCount) - 1;
        int t2 = readIntRange("Second team (1-" + to_string(teamCount) + "): ", 1, teamCount) - 1;

        if (t1 == t2) {
            cout << "A team does not play against itself.\n";
        } else {
            int fIdx = fixtureMatrix[t1][t2];
            if (fIdx == -1) {
                cout << "No fixture scheduled between " << teamNames[t1] << " and " << teamNames[t2] << ".\n";
            } else if (!matchPlayed[fIdx]) {
                cout << "Fixture between " << teamNames[t1] << " and " << teamNames[t2] << " has not been played yet.\n";
            } else {
                int h = matchHome[fIdx];
                int a = matchAway[fIdx];
                cout << "Result: " << teamNames[h] << " " << matchHomeGoals[fIdx]
                     << " - " << matchAwayGoals[fIdx] << " " << teamNames[a] << "\n";
            }
        }
    }
}

int main() {
    initializeSystem();

    bool running = true;
    while (running) {
        displayMenu();
        int choice = readIntRange("Enter your choice (0-9): ", 0, 9);

        switch (choice) {
            case 1:
                registerTeams();
                break;
            case 2:
                displayTeams();
                break;
            case 3:
                generateFixtures();
                break;
            case 4:
                displayFixtures();
                break;
            case 5:
                enterMatchResults();
                break;
            case 6:
                displayStandings();
                break;
            case 7:
                displayTeamStats();
                break;
            case 8:
                declareWinner();
                break;
            case 9:
                displayReports();
                break;
            case 0:
                running = false;
                cout << "Exiting Football Tournament Management System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }

    return 0;
}