#include "lexer.h"
#include "verilog_parser.h"
#include <iostream>
#include <vector>
#include <set>
#include <map>

using namespace std;

struct DesignCells {
    string filename;
    map<string, int> cellCounts;
    int totalCells;
};

void parseAndDisplayNetlist(string filename) {
    cout << "\n" << "=====================================================" << endl;
    cout << "Parsing: " << filename << endl;
    cout << "=====================================================" << endl;
    
    // Step 1: Tokenize Verilog file
    cout << "Step 1: Tokenizing..." << endl;
    Lexer lexer(filename);
    vector<Token> tokens = lexer.tokenize();
    cout << "Total tokens: " << tokens.size() << endl << endl;
    
    // Step 2: Parse to extract cells
    cout << "Step 2: Parsing cells..." << endl;
    VerilogParser parser(tokens);
    parser.parse();
    
    // Step 3: Display results
    cout << "\n===== CELL SUMMARY =====" << endl;
    map<string, int> cellCounts = parser.getCellCounts();
    
    cout << "\nCell Type          | Count" << endl;
    cout << "-------------------|-------" << endl;
    
    for (const auto& pair : cellCounts) {
        cout << pair.first << " | " << pair.second << endl;
    }
    
    cout << "\n===== STATISTICS =====" << endl;
    cout << "Total Cells: " << parser.getTotalCellCount() << endl;
    cout << "Cell Types: " << cellCounts.size() << endl;
    cout << endl;
}

void displayAllCellsStatistics(vector<DesignCells>& designs) {
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║            ALL CELLS STATISTICS (ALL DESIGNS)                 ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    
    if (designs.empty()) return;
    
    // Collect all unique cell types
    set<string> allCellTypes;
    for (const auto& design : designs) {
        for (const auto& pair : design.cellCounts) {
            allCellTypes.insert(pair.first);
        }
    }
    
    cout << "\nCell Type          | Gate1 Count | Gate2 Count | Gate3 Count | Total" << endl;
    cout << "-------------------|-------------|-------------|-------------|--------" << endl;
    
    int grandTotal = 0;
    for (const auto& cellType : allCellTypes) {
        int g1 = (designs[0].cellCounts.count(cellType) ? designs[0].cellCounts[cellType] : 0);
        int g2 = (designs[1].cellCounts.count(cellType) ? designs[1].cellCounts[cellType] : 0);
        int g3 = (designs[2].cellCounts.count(cellType) ? designs[2].cellCounts[cellType] : 0);
        int total = g1 + g2 + g3;
        grandTotal += total;
        
        printf("%-18s | %11d | %11d | %11d | %6d\n",
               cellType.c_str(), g1, g2, g3, total);
    }
    
    cout << "===================|=============|=============|=============|========" << endl;
    cout << "TOTALS             | " << designs[0].totalCells << " | " 
         << designs[1].totalCells << " | " 
         << designs[2].totalCells << " | " << grandTotal << endl;
    cout << "\nTotal Unique Cell Types: " << allCellTypes.size() << endl;
}

void displayCommonCellsStatistics(vector<DesignCells>& designs) {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║            COMMON CELLS STATISTICS                 ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    if (designs.empty()) return;
    
    // Find cells in all three designs
    set<string> commonToAll;
    set<string> currentSet;
    
    // Initialize with cells from first design
    for (const auto& pair : designs[0].cellCounts) {
        currentSet.insert(pair.first);
    }
    
    // Intersect with other designs
    for (size_t i = 1; i < designs.size(); i++) {
        set<string> nextSet;
        for (const auto& pair : designs[i].cellCounts) {
            if (currentSet.count(pair.first) > 0) {
                nextSet.insert(pair.first);
            }
        }
        currentSet = nextSet;
    }
    commonToAll = currentSet;
    
    // Find cells in exactly 2 designs
    map<string, vector<int>> cellAppearance; // cellType -> list of design indices
    
    for (size_t i = 0; i < designs.size(); i++) {
        for (const auto& pair : designs[i].cellCounts) {
            cellAppearance[pair.first].push_back(i);
        }
    }
    
    // Cells appearing in all 3 designs
    cout << "\n===== CELLS IN ALL 3 DESIGNS =====" << endl;
    cout << "Cell Type          | Gate1 | Gate2 | Gate3 | Total" << endl;
    cout << "-------------------|-------|-------|-------|--------" << endl;
    
    int totalCommonInstances = 0;
    for (const auto& cellType : commonToAll) {
        int gate1_count = designs[0].cellCounts[cellType];
        int gate2_count = designs[1].cellCounts[cellType];
        int gate3_count = designs[2].cellCounts[cellType];
        int total = gate1_count + gate2_count + gate3_count;
        totalCommonInstances += total;
        
        printf("%-18s | %5d | %5d | %5d | %6d\n",
               cellType.c_str(), gate1_count, gate2_count, gate3_count, total);
    }
    
    cout << "\nCommon Cell Types: " << commonToAll.size() << endl;
    cout << "Total Common Cell Instances: " << totalCommonInstances << endl;
    
    // Cells appearing in exactly 2 designs
    cout << "\n===== CELLS IN EXACTLY 2 DESIGNS =====" << endl;
    cout << "Cell Type          | Appears In" << endl;
    cout << "-------------------|------------------" << endl;
    
    int twoDesignCount = 0;
    for (const auto& pair : cellAppearance) {
        if (pair.second.size() == 2) {
            twoDesignCount++;
            string appears = "";
            for (int idx : pair.second) {
                if (!appears.empty()) appears += " + ";
                appears += "gate" + to_string(idx + 1) + ".v";
            }
            cout << pair.first << " | " << appears << endl;
        }
    }
    cout << "\nCell Types in 2 designs: " << twoDesignCount << endl;
    
    // Cells appearing in only 1 design
    cout << "\n===== CELLS IN ONLY 1 DESIGN =====" << endl;
    
    int oneDesignCount = 0;
    for (const auto& pair : cellAppearance) {
        if (pair.second.size() == 1) {
            oneDesignCount++;
        }
    }
    cout << "Cell Types appearing in only 1 design: " << oneDesignCount << endl;
    
    // Overall statistics
    cout << "\n===== OVERALL STATISTICS =====" << endl;
    cout << "Total unique cell types: " << cellAppearance.size() << endl;
    cout << "  - In all 3 designs: " << commonToAll.size() << endl;
    cout << "  - In exactly 2 designs: " << twoDesignCount << endl;
    cout << "  - In only 1 design: " << oneDesignCount << endl;
}

int main() {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║     VERILOG NETLIST PARSER - ALL DESIGNS          ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    // Parse all three gate files
    vector<string> netlists = {
        "netlist/gate1.v",
        "netlist/gate2.v",
        "netlist/gate3.v"
    };
    
    vector<DesignCells> designs;
    
    // Parse each netlist and store data
    for (const auto& netlist : netlists) {
        parseAndDisplayNetlist(netlist);
        
        Lexer lexer(netlist);
        vector<Token> tokens = lexer.tokenize();
        VerilogParser parser(tokens);
        parser.parse();
        
        DesignCells dc;
        dc.filename = netlist;
        dc.cellCounts = parser.getCellCounts();
        dc.totalCells = parser.getTotalCellCount();
        
        designs.push_back(dc);
    }
    
    // Summary comparison
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║                 SUMMARY REPORT                     ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
    
    cout << "\nDesign File          | Total Cells | Cell Types" << endl;
    cout << "--------------------|-------------|-----------" << endl;
    
    for (const auto& dc : designs) {
        printf("%-20s | %11d | %10d\n", 
               dc.filename.c_str(), 
               dc.totalCells,
               (int)dc.cellCounts.size());
    }
    
    // Display common cells statistics
    displayCommonCellsStatistics(designs);
    
    // Display all cells statistics
    displayAllCellsStatistics(designs);
    
    return 0;
}
