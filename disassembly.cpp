#include <iostream>     // for use of cin, cout, endl
#include <string>       // for use of strings, string member functions
#include <cmath>        // for use of pow(x,y) function
// NO OTHER LIBRARIES ARE ALLOWED!

using namespace std;

// function: disassemble takes in a string representing
//          an assembled MIPS instruction as a string
//          and returns the instruction itself
//
//          This is a limited disassembler: we can safely assume the input is:
//          a) legitimate (an actual MIPS instruction)
//          b) is ONLY an I-type and ONLY one of: addi, addiu, andi, ori, slti, sltiu
//          c) has ONLY registers $t0 thru $t7, or $s0 thru $s7 in the instruction
//
string disassemble( string hex ) {

    // Convert hex string to unsigned integer manually
    unsigned int instruction = 0;

    for (int i = 0; i < hex.length(); i++) {
        char c = hex[i];
        instruction <<= 4;

        if (c >= '0' && c <= '9')
            instruction += (c - '0');
        else if (c >= 'A' && c <= 'F')
            instruction += (c - 'A' + 10);
        else if (c >= 'a' && c <= 'f')
            instruction += (c - 'a' + 10);
    }

    // Extract fields using bit masking and shifting
    unsigned int opcode = (instruction >> 26) & 0x3F;
    unsigned int rs     = (instruction >> 21) & 0x1F;
    unsigned int rt     = (instruction >> 16) & 0x1F;
    int immediate       = instruction & 0xFFFF;

    // Sign-extend immediate (16-bit to 32-bit)
    if (immediate & 0x8000)
        immediate -= 0x10000;

    // Determine instruction name
    string op;
    if (opcode == 8)       op = "addi";
    else if (opcode == 9)  op = "addiu";
    else if (opcode == 12) op = "andi";
    else if (opcode == 13) op = "ori";
    else if (opcode == 10) op = "slti";
    else if (opcode == 11) op = "sltiu";

    // Convert register number to string
    string rs_str, rt_str;

    if (rs >= 8 && rs <= 15)
        rs_str = "$t" + to_string(rs - 8);
    else if (rs >= 16 && rs <= 23)
        rs_str = "$s" + to_string(rs - 16);

    if (rt >= 8 && rt <= 15)
        rt_str = "$t" + to_string(rt - 8);
    else if (rt >= 16 && rt <= 23)
        rt_str = "$s" + to_string(rt - 16);

    // Construct final instruction string
    string result = op + " " + rt_str + ", " + rs_str + ", " + to_string(immediate);

    return result;
}

int main() {
// Do NOT change ANY code in main() function!!
//      or you will fail this task (get a zero)

    string hex, inst;
    
    cout << "Enter your assembled instruction as a hex number: 0x";
    cin >> hex;
    
    inst = disassemble( hex );
    cout << "Your instruction is:\n" << inst << endl;

    return 0;
}
