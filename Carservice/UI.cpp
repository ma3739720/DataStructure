#include "UI.h"
#include <conio.h>      // _getch()

// "=============== title ===============" ('=' for the big sections, '-' for the small ones,
// as drawn in the Program Interface page)
// Two "\n" first = a blank line before every section, so the screen is easy to read.
void UI::header(std::ostream& out, const char* title, char fill)
{
    out << "\n\n";                                   // blank line(s) before each section
    for (int i = 0; i < 14; i++) out << fill;
    out << " " << title << " ";
    for (int i = 0; i < 14; i++) out << fill;
    out << "\n";
}

// ---------------- input (Phase 2) ----------------

// Reads one whole line (a file name may contain spaces) and removes what is left of the line
// of the previous input. Returns false when there is nothing more to read (end of input).
static bool readLine(char* buffer, int size)
{
    while (true)
    {
        if (!std::cin.getline(buffer, size)) return false;
        if (buffer[0] != '\0') return true;          // an empty line is skipped: ask again
    }
}

// "Select the program mode". Asks again until the answer is 1 (interactive) or 2 (silent).
// If there is no input at all (end of input), the silent mode is used, so the program never loops forever.
InterfaceMode UI::readMode()
{
    while (true)
    {
        char line[64];
        std::cout << "Select the program mode:\n"
                  << "  1 - Interactive (see every timestep, press a key to continue)\n"
                  << "  2 - Silent (only the output file is produced)\n"
                  << "Your choice: ";
        if (!readLine(line, 64)) return SILENT_MODE;
        if (line[0] == '1' && line[1] == '\0') return INTERACTIVE_MODE;
        if (line[0] == '2' && line[1] == '\0') return SILENT_MODE;
        std::cout << "Please type 1 or 2.\n";
    }
}

bool UI::readInputFileName(char* name, int size)
{
    std::cout << "Enter the input file name: ";
    return readLine(name, size);
}

bool UI::readOutputFileName(char* name, int size)
{
    std::cout << "Enter the output file name: ";
    return readLine(name, size);
}

// ---------------- messages ----------------
// In silent mode the program prints only these two lines (no details of the simulation).
void UI::printSilentStart()
{
    std::cout << "Simulation Starts in silent mode ...\n";
}

void UI::printSilentEnd()
{
    std::cout << "Simulation ends, Output file created\n";
}

void UI::printMessage(const char* text)
{
    std::cout << text << "\n";
}

// ---------------- output ----------------
// Every list prints itself (count + items). The UI only chooses the label and the order.
// Which function prints what:
//   - IDLE / ERLY / LATE / REDY : their own Print() , they print "<n> LABEL: items"
//   - WAIT_MU / WAIT_EU / WAIT_WU : their own print() 
//   - plain lab queues, priority queues and stacks : the print() added to the lab classes,
//     preceded by the count from GetCount()
void UI::printAll(int timestep,
    IDLE_List& idle, ERLY_List& erly, LATE_List& late, REDY_List& redy,
    LinkedQueue<DiagBay*>& freeDiag, priQueue<Car*>& diagCars,
    WAIT_MU& waitMU, WAIT_EU& waitEU, WAIT_WU& waitWU,
    LinkedQueue<MechBay*>& freeMU, LinkedQueue<ElecBay*>& freeEU, LinkedQueue<WashBay*>& freeWU,
    priQueue<Car*>& inServ,
    ArrayStack<Car*>& cancelled, ArrayStack<Car*>& finished)
{
    std::ostream& out = std::cout;

    out << "\n\n";                                      
    out << "Current Timestep:" << timestep << "\n";

    header(out, "IDLE Cars [CarID, VT, PT]", '=');
    idle.Print(out, 15);                              // only the FIRST 15 cars 

    // The doc shows ERLY, LATE and REDY under one title
    header(out, "ERLY & LATE & REDY Cars [CarID, VT, PT]", '=');
    erly.Print(out);                                  // "<n> ERLY: ..."
    late.Print(out);                                  // "<n> LATE: ..."
    redy.Print(out);                                  // "<n> REDY: ..."

    // Free bays print as "D4, D1, D10": the separator ", " is passed to print()
    header(out, "Free Diagnosis Bays IDs", '-');
    out << freeDiag.GetCount() << " Diag Bays: ";      freeDiag.print(out, ", ");   out << "\n";

    // Each car in diagnosis prints with the bay it points to, e.g. [C18, D1]
    header(out, "DIAG Cars [CarID, Diag Bay ID]", '=');
    out << diagCars.GetCount() << " Cars in Diag: ";   diagCars.print(out);         out << "\n";

    header(out, "Cars waiting for Service [CarID, Next Serv Time]", '=');
    waitMU.print(out);
    waitEU.print(out);
    waitWU.print(out);

    header(out, "Free Bays IDs", '-');
    out << freeMU.GetCount() << " MB free: ";          freeMU.print(out, ", ");     out << "\n";
    out << freeEU.GetCount() << " EB free: ";          freeEU.print(out, ", ");     out << "\n";
    out << freeWU.GetCount() << " WB free: ";          freeWU.print(out, ", ");     out << "\n";   // ID + remaining capacity

    // Each car in service prints with its bay, e.g. [C73, MB9]
    header(out, "In-Service Cars [CarID, Bay ID]", '=');
    out << inServ.GetCount() << " Cars in Serv: ";     inServ.print(out);           out << "\n";

    // the stacks print the most recent car first = descending order of the time
    header(out, "CNCL Cars [CarID, CancelTime]", '=');
    out << cancelled.GetCount() << " cancelled: ";     cancelled.print(out);        out << "\n";

    header(out, "FNSH Cars [CarID, FinishTime]", '=');
    out << finished.GetCount() << " DONE: ";           finished.print(out);         out << "\n";
}


void UI::printBonus(
    priQueue<Car*>& vipRedy, priQueue<Car*>& vipMU, priQueue<Car*>& vipEU, priQueue<Car*>& vipWU,
    LinkedQueue<Car*>& waitCombo, LinkedQueue<Car*>& rmot,
    priQueue<Car*>& rescuing, LinkedQueue<RescueBay*>& freeRB)
{
    std::ostream& out = std::cout;

    // VIP lists are priority queues: they print from the highest priority
    header(out, "VIP Cars (highest priority first) [CarID, VT, PT]", '=');
    out << vipRedy.GetCount() << " VIP REDY: ";        vipRedy.print(out);          out << "\n";
    out << vipMU.GetCount() << " VIP MB waiting: ";    vipMU.print(out);            out << "\n";
    out << vipEU.GetCount() << " VIP EB waiting: ";    vipEU.print(out);            out << "\n";
    out << vipWU.GetCount() << " VIP WB waiting: ";    vipWU.print(out);            out << "\n";

    header(out, "COMBO Cars waiting for MB + EB [CarID, VT, PT]", '=');
    out << waitCombo.GetCount() << " COMBO waiting: ";   waitCombo.print(out);       out << "\n";

    // A remote car in RMOT prints its distance: [C7, 35km]
    header(out, "RMOT Cars [CarID, Distance]", '=');
    out << rmot.GetCount() << " RMOT: ";                 rmot.print(out);            out << "\n";

    // Free vans print their ID and speed, a car being rescued prints its van: [C12, RB1]
    header(out, "Rescue Vans", '-');
    out << freeRB.GetCount() << " RB free: ";            freeRB.print(out, ", ");    out << "\n";
    out << rescuing.GetCount() << " Cars in Rescue: ";   rescuing.print(out);        out << "\n";
}

// Interactive mode: show the prompt and wait. _getch() returns as soon as ANY key is pressed.
void UI::waitForKey()
{
    std::cout << "\n\n--------------------------------------------------\n"
              << "PRESS ANY KEY TO MOVE TO NEXT STEP !" << std::endl;
    _getch();
}
