#include "UI.h"
#include <conio.h>

void UI::header(std::ostream& out, const char* title, char fill)
{
    out << "\n\n";
    for (int i = 0; i < 14; i++) out << fill;
    out << " " << title << " ";
    for (int i = 0; i < 14; i++) out << fill;
    out << "\n";
}


static bool readLine(char* buffer, int size)
{
    while (true)
    {
        if (!cin.getline(buffer, size)) return false;
        if (buffer[0] != '\0') return true;
    }
}

InterfaceMode UI::readMode()
{
    while (true)
    {
        char line[10];
     cout << "Select the program mode:\n"
                  << "  1 - Interactive (see every timestep, press a key to continue)\n"
                  << "  2 - Silent (only the output file is produced)\n"
                  << "Your choice: ";
        if (!readLine(line, 10)) return SILENT_MODE;
        if (line[0] == '1' && line[1] == '\0') return INTERACTIVE_MODE;
        if (line[0] == '2' && line[1] == '\0') return SILENT_MODE;
        cout << "Please type 1 or 2.\n";
    }
}

bool UI::readInputFileName(char* name, int size)
{
    cout << "Enter the input file name: ";
    return readLine(name, size);
}

bool UI::readOutputFileName(char* name, int size)
{
    cout << "Enter the output file name: ";
    return readLine(name, size);
}

void UI::printSilentStart()
{
    cout << "Simulation Starts in silent mode ...\n";
}

void UI::printSilentEnd()
{
    cout << "Simulation ends, Output file created\n";
}

void UI::printMessage(const char* text)
{
    cout << text << "\n";
}


void UI::printAll(int timestep,
    IDLE_List& idle, ERLY_List& erly, LATE_List& late, REDY_List& redy,
    LinkedQueue<DiagBay*>& freeDiag, priQueue<Car*>& diagCars,
    WAIT_MU& waitMU, WAIT_EU& waitEU, WAIT_WU& waitWU,
    LinkedQueue<MechBay*>& freeMU, LinkedQueue<ElecBay*>& freeEU, LinkedQueue<WashBay*>& freeWU,
    priQueue<Car*>& inServ,
    ArrayStack<Car*>& cancelled, ArrayStack<Car*>& finished)
{
 ostream& out = cout;

    out << "\n\n";                                      
    out << "Current Timestep:" << timestep << "\n";

    header(out, "IDLE Cars [CarID, VT, PT]", '=');
    idle.Print(out, 15);

    header(out, "ERLY & LATE & REDY Cars [CarID, VT, PT]", '=');
    erly.Print(out);
    late.Print(out);
    redy.Print(out);

    header(out, "Free Diagnosis Bays IDs", '-');
    out << freeDiag.GetCount() << " Diag Bays: ";      freeDiag.print(out, ", ");   out << "\n";

    header(out, "DIAG Cars [CarID, Diag Bay ID]", '=');
    out << diagCars.GetCount() << " Cars in Diag: ";   diagCars.print(out);         out << "\n";

    header(out, "Cars waiting for Service [CarID, Next Serv Time]", '=');
    waitMU.print(out);
    waitEU.print(out);
    waitWU.print(out);

    header(out, "Free Bays IDs", '-');
    out << freeMU.GetCount() << " MB free: ";          freeMU.print(out, ", ");     out << "\n";
    out << freeEU.GetCount() << " EB free: ";          freeEU.print(out, ", ");     out << "\n";
    out << freeWU.GetCount() << " WB free: ";          freeWU.print(out, ", ");     out << "\n";

    header(out, "In-Service Cars [CarID, Bay ID]", '=');
    out << inServ.GetCount() << " Cars in Serv: ";     inServ.print(out);           out << "\n";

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
 ostream& out = cout;

    header(out, "VIP Cars (highest priority first) [CarID, VT, PT]", '=');
    out << vipRedy.GetCount() << " VIP REDY: ";        vipRedy.print(out);          out << "\n";
    out << vipMU.GetCount() << " VIP MB waiting: ";    vipMU.print(out);            out << "\n";
    out << vipEU.GetCount() << " VIP EB waiting: ";    vipEU.print(out);            out << "\n";
    out << vipWU.GetCount() << " VIP WB waiting: ";    vipWU.print(out);            out << "\n";

    header(out, "COMBO Cars waiting for MB + EB [CarID, VT, PT]", '=');
    out << waitCombo.GetCount() << " COMBO waiting: ";   waitCombo.print(out);       out << "\n";

    header(out, "RMOT Cars [CarID, Distance]", '=');
    out << rmot.GetCount() << " RMOT: ";                 rmot.print(out);            out << "\n";

    header(out, "Rescue Vans", '-');
    out << freeRB.GetCount() << " RB free: ";            freeRB.print(out, ", ");    out << "\n";
    out << rescuing.GetCount() << " Cars in Rescue: ";   rescuing.print(out);        out << "\n";
}

void UI::waitForKey()
{
    std::cout << "\n\n--------------------------------------------------\n"
              << "PRESS ANY KEY TO MOVE TO NEXT STEP !" << std::endl;
    _getch();
}
