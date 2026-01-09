#include "core/ScheduleDecoder.h"
#include <algorithm>

bool ScheduleDecoder::decode(Schedule&, const ProblemInstance& instance) {
    // Her job için hazır olma zamanı
    LinkedList<std::string> jobIds;
    for (Node<Job>* j = instance.jobs.getHead(); j; j = j->next) {
        jobIds.pushBack(j->data.id);
        for (Node<Operation>* op = j->data.operations.getHead(); op; op = op->next) {
            op->data.startTime = -1;
            op->data.endTime   = -1;
        }
    }

    // Her makine için hazır zaman
    LinkedList<Machine*> machines;
    for (Node<Machine>* m = instance.machines.getHead(); m; m = m->next) {
        machines.pushBack(&m->data);
    }

    // Decode
    bool progress = true;
    while (progress) {
        progress = false;

        for (Node<Machine*>* mNode = machines.getHead(); mNode; mNode = mNode->next) {
            Machine* machine = mNode->data;
            int machineTime = 0;

            for (Node<OpKey>* k = machine->sequence.getHead(); k; k = k->next) {
                const OpKey& key = k->data;
                Job* job = const_cast<Job*>(instance.findJob(key.jobId));
                if (!job) return false;

                // Operation'ı bul
                Operation* op = nullptr;
                for (Node<Operation>* o = job->operations.getHead(); o; o = o->next) {
                    if (o->data.index == key.opIndex) {
                        op = &o->data;
                        break;
                    }
                }
                if (!op) return false;

                if (op->startTime != -1) {
                    machineTime = op->endTime;
                    continue;
                }

                int jobReady = 0;
                if (op->hasPredecessor()) {
                    Job* pj = const_cast<Job*>(instance.findJob(op->jobId));
                    for (Node<Operation>* po = pj->operations.getHead(); po; po = po->next) {
                        if (po->data.index == op->index - 1) {
                            if (po->data.endTime == -1)
                                goto next_machine;
                            jobReady = po->data.endTime;
                        }
                    }
                }

                int start = std::max(machineTime, jobReady);
                op->startTime = start;
                op->endTime   = start + op->duration;
                machineTime   = op->endTime;
                progress = true;
            }
        next_machine:;
        }
    }

    return true;
}