#pragma once
// ============================================================
//  InputReader (Member 4)
//
//  Reads the input file and gives its content to the Center. It is a separate class because
//  the UI class is NOT responsible for reading or writing files (Appendix A).
//
//  FILE FORMAT (as in the "File Format Specifications" page):
//      N_DU N_MU N_EU N_WU        number of bays of each unit (diagnosis, mechanical, electrical, wash)
//      WB_Cap                     how many cars a wash bay can hold
//      Pcancel Presc              cancellation and rescheduling probabilities (0 .. 100)
//      M                          number of cars
//      VT CID PT DD               M lines, one per car (arrival time, ID, appointment time, diagnosis time)
//  The services of a car are NOT in the file: the diagnosis unit generates them at random.
//
//  BONUS: a car line can end with a type (the four numbers above are always required):
//      VT CID PT DD V level       VIP car, level 1..3 (3 = highest priority)
//      VT CID PT DD C             COMBO car: one combined service that needs an MB and an EB at once
//      VT CID PT DD R km          remote car: km away from the center, a rescue van fetches it (VT = PT)
//      VT CID PT DD N             normal car (the N can be left out)
//  A file without these types is read exactly as before.
//
//  Only the C file functions (fopen_s / fscanf_s) are used: no STL and no std::string.
// ============================================================
class Center;

class InputReader
{
public:
    // Reads the file and fills the Center (configure() + one loadCar() per car line).
    // Returns true if everything was read. If not, it returns false and writes the reason
    // in errorMsg (a buffer of msgSize characters).
    bool read(const char* fileName, Center& center, char* errorMsg, int msgSize);
};
