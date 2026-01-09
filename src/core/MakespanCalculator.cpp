#include "core/MakespanCalculator.h"

int MakespanCalculator::calculate(const ProblemInstance& instance) {
    int makespan = -1;

    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        for (Node<Operation>* opNode = jNode->data.operations.getHead();
             opNode; opNode = opNode->next) {

            if (opNode->data.endTime > makespan)
                makespan = opNode->data.endTime;
        }
    }

    return makespan;
}