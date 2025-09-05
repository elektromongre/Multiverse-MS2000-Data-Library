#include <iostream>    // for std::cout, std::cin, std::cerr
#include <iomanip>
#include <stdlib.h>
#include <fstream>     // for std::ifstream (file input
#include <cstdlib>
#include <string>      // for std::string
#include <filesystem>  // for file manipulation
#include <vector>      // for std::vector (dynamic array)
#include <sstream>
#include <random>

using namespace std;
namespace fs = std::filesystem;
random_device rd; // Seed Source
mt19937 gen(rd()); // Mersenne Twister PRNG engine

string SelectOption, OutputLocation, OutputFileName, PatchName, ArrayType;
int PatchType, CurPatchNum, NumPatches, RHI, RLO, MSBLO, MSBHI, LSBLO, LSBHI, Letter;
int ChaosArray[297][5];
int DataColumn[5];
int PatchOutput[297];

void PrintTitleScreen() {
    system("cls");
//                     MAIN TITLE SCREEN
    cout << "********** MultiverSe 2000 **********" << endl;
    cout << "*     KORG MS2000 PATCH RANDOMIZER  *" << endl;
    cout << "*          by eLeKTRoMoNGRe         *" << endl;
    cout << "*                                   *" << endl;
    cout << "*          Make a selection:        *" << endl;
    cout << "*                                   *" << endl;
    cout << "* 1 - GENERATE CHAOTIC RANDOM PATCH *" << endl;
    cout << "*   2 - GENERATE SINGLE LEAD PATCH  *" << endl;
    cout << "*             3 - QUIT              *" << endl;
    cout << "*                                   *" << endl;
    cout << "*************************************" << endl;
}

void ChaoticScreen() {
    system("cls");
//                    CHAOTIC TITLE SCREEN
    cout << "********** MultiverSe 2000 **********" << endl;
    cout << "*      CHAOTIC PATCH RANDOMIZER     *" << endl;
    cout << "*                                   *" << endl;
    cout << "*    THIS SETTING RANDOMIZES ALL    *" << endl;
    cout << "*    VALUES AND MAY REQUIRE MAJOR   *" << endl;
    cout << "*   TWEAKING TO GET USEFUL RESULTS. *" << endl;
    cout << "*                                   *" << endl;
    cout << "*   Random names will be indexed as *" << endl;
    cout << "*   01_XXX, 02_XXX, 03_XXX, 04_XXX, *" << endl;
    cout << "*   etc.in your ouput folder. Patch *" << endl;
    cout << "*    names will match on the synth. *" << endl;
    cout << "*                                   *" << endl;
    cout << "*************************************" << endl;
}

void SinglePatchScreen() {
    system("cls");
//                   SINGLE LEAD TITLE SCREEN
    cout << "********** MultiverSe 2000 **********" << endl;
    cout << "*    SINGLE LEAD PATCH RANDOMIZER   *" << endl;
    cout << "*                                   *" << endl;
    cout << "*   GENERATE A RANDOM PATCH WITHIN  *" << endl;
    cout << "*   A CONTROLLED RANGE THAT RESULTS *" << endl;
    cout << "*  IN A SINGLE LEAD VOICE TYPE. YOU *" << endl;
    cout << "*  STILL MAY NEED TO TWEAK SETTINGS *" << endl;
    cout << "*   FURTHER TO GET USABLE RESULTS.  *" << endl;
    cout << "*                                   *" << endl;
    cout << "*   Random names will be indexed as *" << endl;
    cout << "*   01_XXX, 02_XXX, 03_XXX, 04_XXX, *" << endl;
    cout << "*   etc.in your ouput folder. Patch *" << endl;
    cout << "*    names will match on the synth. *" << endl;
    cout << "*                                   *" << endl;
    cout << "*************************************" << endl;
}

void GetOutputDirectory() {
//  CHECK & SET DIRECTORY OUTPUT
    cout << "ENTER A VALID DIRECTORY TO OUTPUT PATCHES: ";
    cin.clear();
    cin >> OutputLocation;

if (fs::exists(OutputLocation) && fs::is_directory(OutputLocation)) {
    }
      else {
        if (PatchType == 1) {
    ChaoticScreen(); }
        if (PatchType == 2) {
    SinglePatchScreen(); }

    cout << "That folder does not exist! Try again!\n";
    GetOutputDirectory();
   }
}

void GetNumberPatches() {
//  GET NUMBER OF PATCHES AND RESET PATCH COUNTER
cin.clear();
cout << "ENTER THE NUMBER OF PATCHES TO GENERATE (1 - 100 max): ";

    while (!(cin >> NumPatches)) { //
        ChaoticScreen();
        cout << "Invalid amount! Try again!" << endl;
        cout << "ENTER THE NUMBER OF PATCHES TO GENERATE (1 - 100 max): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

    if (NumPatches > 100 || NumPatches <= 0) {
        cout << "Must be between 1 and 100!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        GetNumberPatches();
    }

    cin.clear();
    cin.ignore();
    cout << endl;
    CurPatchNum = 1;
    }

void LoadArrayType() {
string filename;
if (PatchType == 1) filename = "CHAOSPARAMS.TXT";
else if (PatchType == 2) filename = "SLDPARAMS.TXT";

ifstream infile(filename);
if (!infile) {
    cerr << "Error: DATABASE COULD NOT BE LOADED";
    return;
     }


for (int i = 0; i <297; i++) {
    string DataLine;
    getline(infile, DataLine);
    stringstream ss(DataLine);
    string DataValue;

    int j = 0;
    while(getline(ss, DataValue, '|') && j < 5) {
        ChaosArray[i][j] = stoi(DataValue);
        j++;
        }
    }
}

void SavePatch(const string& filename, int PatchOutput[297]) {
    // Combine folder path and filename
    string fullPath = OutputLocation + "/" + filename;
    ofstream outFile(fullPath, ios::binary);

    if (!outFile) {
        cerr << "Error: could not open " << fullPath << " for writing.\n";
        return;
    }

    // Write Random Patch Data from PatchOutput
    for (int i = 0; i < 297; i++) {
        unsigned char byte = static_cast<unsigned char>(PatchOutput[i]);
        outFile.write(reinterpret_cast<char*>(&byte), 1);
    }
        outFile.close();
    }

void GenerateRandom(int ChaosArray[][5], int PatchOutput[]) {
//  READ LOADED PARAMETER FILE, DETERMINE ACTION TYPE & GENERATE RANDOM DATA
    for (int i = 0; i < 297; i++) {
        int ActionCode = ChaosArray[i][0];
        int DataColumn[5]; // local helper

        switch (ActionCode) {
        case 0: {
        //  USE FIXED VALUE AT PatchOutput[i]
            PatchOutput[i] = ChaosArray[i][1];
//            cout << endl << "ACTION TYPE 0 BYTE " << (i + 1) << " is " << PatchOutput[i];
            break;
        }

        case 1: {
        //  USE RANDOM VALUE RANGE AT PatchOutput[i]
            int RLO = ChaosArray[i][1];
            int RHI = ChaosArray[i][2];
            uniform_int_distribution<> dist(RLO, RHI);
            PatchOutput[i] = dist(gen);
            // cout << endl << "ACTION TYPE 1 BYTE " << (i + 1) << " is " << PatchOutput[i];
            break;
        }

        case 2: {
        //  GENERATE TWO SEPARATE HI & LO BITS
            int MSBLO = ChaosArray[i][1];
            int MSBHI = ChaosArray[i][2];
            int LSBLO = ChaosArray[i][3];
            int LSBHI = ChaosArray[i][4];

            uniform_int_distribution<> distMSB(MSBLO, MSBHI);
            uniform_int_distribution<> distLSB(LSBLO, LSBHI);

            int MSB = distMSB(gen);
            int LSB = distMSB(gen);
            PatchOutput[i] = (MSB * 16) + LSB;
// OLD CODE DIDNT CONVERT HEX RIGHT: PatchOutput[i] = (MSB << 4) | LSB;
//            cout << endl << "ACTION TYPE 2 BYTE " << (i + 1) << " is " << PatchOutput[i];
            break;
        }

        case 3: {
        //  USE MULTIPLE CHOICE VALUES
            vector<int> Options;

            for (int c = 1; c <= 4; c++) {
                DataColumn[c] = ChaosArray[i][c];
                if (DataColumn[c] != 666) {
                    Options.push_back(DataColumn[c]);
                }
            }

            if (!Options.empty()) {
                uniform_int_distribution<> dist(0, Options.size() - 1);
                int choiceIndex = dist(gen);
                PatchOutput[i] = Options[choiceIndex];
 //               cout << endl << "ACTION TYPE 3 BYTE " << (i + 1) << " is " << PatchOutput[i] << " with choices available = " << Options.size();
            } else {
                PatchOutput[i] = 0;
            }
            break;
        }

        default: {
            PatchOutput[i] = 0;
            break;
        }
        }
    }
//// MAKE THE FILE NAME SAME AS RANDOMLY GENERATED PATCHNAME
    PatchName = "";
    Letter = 6;
    while (Letter <= 12) {
            PatchName.push_back(static_cast<char>(PatchOutput[Letter]));
            Letter++;
            }
        Letter = 14;
    while (Letter <= 19) {
            PatchName.push_back(static_cast<char>(PatchOutput[Letter]));
            Letter++;
            }
    PatchName = PatchName.substr(0,12);
    OutputFileName = to_string(CurPatchNum) + "_" + PatchName + ".SYX";
    cout << "GENERATING PATCH " << CurPatchNum << " of " << NumPatches << ": " << OutputFileName << endl;

    //Advance Patch Count and save file
    SavePatch(OutputFileName, PatchOutput);
    CurPatchNum++;

    if (CurPatchNum > NumPatches) {
        cout << endl << "Successfully generated " << NumPatches << " patches in folder " << OutputLocation << endl;
    }
    else {
            GenerateRandom(ChaosArray, PatchOutput);
    }

}

int main() {
PrintTitleScreen();
cout << "Enter selection: ";
cin.clear();
getline(cin, SelectOption);
    if (SelectOption == "1") {
        // Load ChaoticScreen
        PatchType = 1;
        ChaoticScreen();
        GetOutputDirectory();
        GetNumberPatches();
        LoadArrayType();
        GenerateRandom(ChaosArray, PatchOutput);
    }
    if (SelectOption == "2") {
        // Load SinglePatchScreen
        PatchType = 2;
        SinglePatchScreen();
        GetOutputDirectory();
        GetNumberPatches();
        LoadArrayType();
        GenerateRandom(ChaosArray, PatchOutput);
    }
    if (SelectOption == "3") {
        return 0;
    }
// cout << endl << "-----END OF MAIN CODE-----";
return 0;
         }


