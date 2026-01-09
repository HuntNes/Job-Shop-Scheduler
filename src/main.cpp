#include <iostream>

#include "core/InputParser.h"
#include "core/Heuristics.h"
#include "core/ScheduleDecoder.h"
#include "core/FeasibilityChecker.h"
#include "core/MakespanCalculator.h"
#include "core/LocalSearch.h"
#include "core/GanttPrinter.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: ./project <input.json>\n";
        return 1;
    }

    try {
        // 1) Parse input
        ProblemInstance instance = InputParser::parseFromJsonFile(argv[1]);
        std::cout << "Input parsed successfully.\n";

        // 2) Apply guaranteed feasible heuristic
        std::cout << "Applying heuristic (Feasible)...\n";
        Heuristics::applyFeasible(instance);

        // 3) Decode schedule
        Schedule dummy;
        if (!ScheduleDecoder::decode(dummy, instance)) {
            std::cerr << "Decode failed.\n";
            return 1;
        }
        std::cout << "Schedule decoded.\n";

        // 4) Feasibility check
        if (!FeasibilityChecker::isValid(instance)) {
            std::cerr << "Schedule is NOT feasible.\n";
        } else {
            std::cout << "Schedule is feasible.\n";
        }

        // 5) Initial makespan
        int makespan = MakespanCalculator::calculate(instance);
        std::cout << "Initial makespan = " << makespan << "\n";

        // 6) Local Search
        std::cout << "Applying local search...\n";
        int improvedMakespan = LocalSearch::improve(instance);
        std::cout << "Improved makespan = " << improvedMakespan << "\n";

        GanttPrinter::print(instance);
        
        std::cout << "Pipeline completed successfully.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}