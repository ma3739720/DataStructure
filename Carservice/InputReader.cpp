#include "InputReader.h"
#include "Center.h"
#include <cstdio>

// The lab ArrayStack that holds the finished / cancelled cars has room for 5000 cars,
// so a bigger input file could not be simulated.
static const int MAX_CARS = 5000;

// Writes the reason of a failure in the caller's buffer.
static bool fail(char* errorMsg, int msgSize, const char* text, int number = 0)
{
    if (errorMsg && msgSize > 0)
        snprintf(errorMsg, msgSize, text, number);
    return false;
}

bool InputReader::read(const char* fileName, Center& center, char* errorMsg, int msgSize)
{
    FILE* f = nullptr;
    if (fopen_s(&f, fileName, "r") != 0 || f == nullptr)
    {
        if (errorMsg && msgSize > 0)
            snprintf(errorMsg, msgSize, "Cannot open the input file '%s'.", fileName);
        return false;
    }

    // ---- the 4 header lines ----
    int nDU, nMU, nEU, nWU, washCap, pcancel, presc, m;

    if (fscanf_s(f, "%d %d %d %d", &nDU, &nMU, &nEU, &nWU) != 4)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Line 1 must contain 4 numbers: N_DU N_MU N_EU N_WU.");
    }
    if (nDU < 1 || nMU < 1 || nEU < 1 || nWU < 1)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Every unit needs at least one bay (line 1).");
    }

    if (fscanf_s(f, "%d", &washCap) != 1 || washCap < 1)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Line 2 must contain the wash bay capacity (a number of at least 1).");
    }

    if (fscanf_s(f, "%d %d", &pcancel, &presc) != 2)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Line 3 must contain 2 numbers: Pcancel Presc.");
    }
    if (pcancel < 0 || pcancel > 100 || presc < 0 || presc > 100)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Pcancel and Presc must be between 0 and 100 (line 3).");
    }

    if (fscanf_s(f, "%d", &m) != 1 || m < 0)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Line 4 must contain the number of cars M.");
    }
    if (m > MAX_CARS)
    {
        fclose(f);
        return fail(errorMsg, msgSize, "Too many cars: the limit is %d.", MAX_CARS);
    }

    // The Center is configured BEFORE the cars are loaded (it makes the bays with the file sizes).
    center.configure(nDU, nMU, nEU, nWU, washCap, pcancel, presc);

    // ---- the M car lines:  VT CID PT DD  [type [value]] ----
    // A line is read as a whole, so the optional bonus type at its end can be recognised:
    //     VT CID PT DD            a normal car
    //     VT CID PT DD N          a normal car (the N is optional)
    //     VT CID PT DD V level    a VIP car, level 1..3 (3 = highest priority)
    //     VT CID PT DD C          a COMBO car (needs an MB and an EB at the same time)
    //     VT CID PT DD R km       a remote car, km away from the center (VT = PT is forced)
    char line[256];
    for (int i = 1; i <= m; i++)
    {
        // next line that is not empty (the end of the previous line is still in the buffer)
        bool got = false;
        while (fgets(line, 256, f))
        {
            int k = 0;
            while (line[k] == ' ' || line[k] == '\t' || line[k] == '\r' || line[k] == '\n') k++;
            if (line[k] != '\0') { got = true; break; }
        }

        int vt, cid, pt, dd, value = 0;
        char kind = 'N';
        int fields = got ? sscanf_s(line, "%d %d %d %d %c %d", &vt, &cid, &pt, &dd, &kind, 1, &value) : 0;
        if (fields < 4)
        {
            fclose(f);
            return fail(errorMsg, msgSize, "The car line number %d is missing or incomplete.", i);
        }
        if (vt < 1 || cid < 1 || pt < 1 || dd < 1)
        {
            fclose(f);
            return fail(errorMsg, msgSize, "The car line number %d has a number smaller than 1.", i);
        }

        int vipLevel = 0, distance = 0;
        bool combo = false;
        if (fields >= 5)
        {
            if (kind >= 'a' && kind <= 'z') kind = (char)(kind - 'a' + 'A');      // v, c, r also work
            if (kind == 'V')
            {
                if (fields < 6 || value < 1 || value > 3)
                {
                    fclose(f);
                    return fail(errorMsg, msgSize, "The car line number %d: a VIP car needs a level from 1 to 3 (V 2).", i);
                }
                vipLevel = value;
            }
            else if (kind == 'C')
            {
                combo = true;
            }
            else if (kind == 'R')
            {
                if (fields < 6 || value < 1 || value > 999)
                {
                    fclose(f);
                    return fail(errorMsg, msgSize, "The car line number %d: a remote car needs its distance in km (R 35).", i);
                }
                distance = value;
                pt = vt;                         // a remote car asks for help at its arrival time: VT = PT
            }
            else if (kind != 'N')
            {
                fclose(f);
                return fail(errorMsg, msgSize, "The car line number %d has an unknown type (use N, V, C or R).", i);
            }
        }
        center.loadCar(cid, pt, vt, dd, vipLevel, combo, distance);   // puts the car in IDLE, sorted by VT
    }

    fclose(f);
    return true;
}
