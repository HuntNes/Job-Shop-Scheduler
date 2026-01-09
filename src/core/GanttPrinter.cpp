#include "core/GanttPrinter.h"
#include <iostream>

void GanttPrinter::print(const ProblemInstance& instance) {
    std::cout << "\n========== ASCII GANTT ==========\n";

    // Her makine için yazdır
    for (Node<Machine>* mNode = instance.machines.getHead();
         mNode; mNode = mNode->next) {

        const Machine& machine = mNode->data;
        std::cout << "Machine " << machine.id << ":\n";

        for (Node<OpKey>* k = machine.sequence.getHead();
             k; k = k->next) {

            const OpKey& key = k->data;
            const Job* job = instance.findJob(key.jobId);
            if (!job) continue;

            const Operation* op = nullptr;
            for (Node<Operation>* o = job->operations.getHead();
                 o; o = o->next) {
                if (o->data.index == key.opIndex) {
                    op = &o->data;
                    break;
                }
            }
            if (!op) continue;

            std::cout << "| "
                      << op->jobId << "#" << op->index
                      << " [" << op->startTime
                      << "-" << op->endTime << "] ";
        }
        std::cout << "|\n\n";
    }

    std::cout << "=================================\n";
}