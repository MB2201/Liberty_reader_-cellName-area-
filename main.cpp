#include "lexer.h"
#include "parser.h"
#include "verilog_parser.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <iomanip>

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

void displayAreaStatistics(vector<DesignCells>& designs, map<string, double>& cellAreas) {
    cout << "\n╔════════════════════════════════════════════════════════════════════════════╗" << endl;
    cout <<   "║                    AREA ANALYSIS (ALL DESIGNS)                             ║" << endl;
    cout <<   "╚════════════════════════════════════════════════════════════════════════════╝" << endl;
    
    if (designs.empty()) return;
    
    cout << "\nCell Type          | Cell Area | Gate1 Count | Gate1 Area  | Gate2 Count | Gate2 Area  | Gate3 Count | Gate3 Area  | Total Count | Total Area" << endl;
    cout << "-------------------|-----------|-------------|-------------|-------------|-------------|-------------|-------------|-------------|------------" << endl;
    
    double grandTotalArea = 0;
    int grandTotalCount = 0;
    
    // Collect all unique cell types
    set<string> allCellTypes;
    for (const auto& design : designs) {
        for (const auto& pair : design.cellCounts) {
            allCellTypes.insert(pair.first);
        }
    }
    
    for (const auto& cellType : allCellTypes) {
        int g1_count = (designs[0].cellCounts.count(cellType) ? designs[0].cellCounts[cellType] : 0);
        int g2_count = (designs[1].cellCounts.count(cellType) ? designs[1].cellCounts[cellType] : 0);
        int g3_count = (designs[2].cellCounts.count(cellType) ? designs[2].cellCounts[cellType] : 0);
        int total_count = g1_count + g2_count + g3_count;
        
        double area = (cellAreas.count(cellType) ? cellAreas[cellType] : 0);
        
        double g1_area = g1_count * area;
        double g2_area = g2_count * area;
        double g3_area = g3_count * area;
        double total_area = g1_area + g2_area + g3_area;
        
        grandTotalArea += total_area;
        grandTotalCount += total_count;
        
        printf("%-18s | %9.6f | %11d | %11.6f | %11d | %11.6f | %11d | %11.6f | %11d | %10.6f\n",
               cellType.c_str(), 
               area,
               g1_count, g1_area,
               g2_count, g2_area,
               g3_count, g3_area,
               total_count, total_area);
    }
    
    cout << "===================|===========|=============|=============|=============|=============|=============|=============|=============|============" << endl;
    cout << "\nTotal Design Areas:" << endl;
    cout << "  Gate1: ";
    double gate1_total = 0;
    for (const auto& pair : designs[0].cellCounts) {
        double area = (cellAreas.count(pair.first) ? cellAreas[pair.first] : 0);
        gate1_total += pair.second * area;
    }
    cout << fixed << setprecision(6) << gate1_total << endl;
    
    cout << "  Gate2: ";
    double gate2_total = 0;
    for (const auto& pair : designs[1].cellCounts) {
        double area = (cellAreas.count(pair.first) ? cellAreas[pair.first] : 0);
        gate2_total += pair.second * area;
    }
    cout << fixed << setprecision(6) << gate2_total << endl;
    
    cout << "  Gate3: ";
    double gate3_total = 0;
    for (const auto& pair : designs[2].cellCounts) {
        double area = (cellAreas.count(pair.first) ? cellAreas[pair.first] : 0);
        gate3_total += pair.second * area;
    }
    cout << fixed << setprecision(6) << gate3_total << endl;
    
    cout << "\n  GRAND TOTAL: " << fixed << setprecision(6) << (gate1_total + gate2_total + gate3_total) << endl;
    cout << "  TOTAL CELLS: " << grandTotalCount << endl;
}

int main() {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout <<   "║    LIBERTY + VERILOG PARSER - CELL AREA ANALYSIS   ║" << endl;
    cout <<   "╚════════════════════════════════════════════════════╝" << endl;
    
    // ===== STEP 1: Parse Liberty file for cell areas =====
    cout << "\n===== PARSING LIBERTY LIBRARY =====" << endl;
    cout << "Tokenizing Liberty.lib..." << endl;
    Lexer libertylexer("Liberty.lib");
    vector<Token> libertyTokens = libertylexer.tokenize();
    cout << "Total tokens: " << libertyTokens.size() << endl;
    
    cout << "Parsing cells and areas..." << endl;
    Parser libertyParser(libertyTokens);
    libertyParser.parseLibrary();
    
    cout << "Extracting cell areas..." << endl;
    vector<Cell> libertyCells = libertyParser.getCells();
    map<string, double> cellAreas;
    
    for (const auto& cell : libertyCells) {
        cellAreas[cell.name] = cell.area;
    }
    
    cout << "Total cells in library: " << libertyCells.size() << endl;
    cout << "Unique cell types extracted: " << cellAreas.size() << endl << endl;
    
    // ===== STEP 2: Parse Verilog netlists =====
    cout << "===== PARSING VERILOG NETLISTS =====" << endl;
    
    vector<string> netlists = {
        "netlist/gate1.v",
        "netlist/gate2.v",
        "netlist/gate3.v"
    };
    
    vector<DesignCells> designs;
    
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
    
    // ===== STEP 3: Calculate and display area statistics =====
    displayAreaStatistics(designs, cellAreas);
    
    return 0;
}
