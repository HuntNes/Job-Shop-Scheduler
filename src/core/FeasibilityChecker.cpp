#include "core/FeasibilityChecker.h"

bool FeasibilityChecker::isValid(const ProblemInstance& instance) {
    // --------------------
    // Kontrol 1: Job precedence
    // --------------------
    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;

        Node<Operation>* prev = nullptr;
        for (Node<Operation>* opNode = job.operations.getHead();
             opNode; opNode = opNode->next) {

            Operation& op = opNode->data;

            // Zaman tutarlılığı
            if (op.startTime < 0 || op.endTime <= op.startTime)
                return false;
            if (op.endTime - op.startTime != op.duration)
                return false;

            // Precedence kontrolü
            if (prev) {
                if (op.startTime < prev->data.endTime)
                    return false;
            }
            prev = opNode;
        }
    }

    // --------------------
    // Kontrol 2: Machine overlap
    // --------------------
    for (Node<Machine>* mNode = instance.machines.getHead();
         mNode; mNode = mNode->next) {

        Machine& machine = mNode->data;

        Operation* prevOp = nullptr;

        for (Node<OpKey>* kNode = machine.sequence.getHead();
             kNode; kNode = kNode->next) {

            const OpKey& key = kNode->data;

            const Job* job = instance.findJob(key.jobId);
            if (!job)
                return false;

            Operation* currentOp = nullptr;
            for (Node<Operation>* opNode = job->operations.getHead();
                 opNode; opNode = opNode->next) {

                if (opNode->data.index == key.opIndex) {
                    currentOp = &opNode->data;
                    break;
                }
            }
            if (!currentOp)
                return false;

            // Aynı makineye ait mi?
            if (currentOp->machineId != machine.id)
                return false;

            // Overlap kontrolü
            if (prevOp) {
                if (currentOp->startTime < prevOp->endTime)
                    return false;
            }
            prevOp = currentOp;
        }
    }

    return true;
}