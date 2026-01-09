#include "core/Heuristics.h"
#include <cstdlib> // rand (şimdilik kullanmıyoruz ama kalabilir)

// --------------------------------------------------
// Helper: clear all machine sequences
// --------------------------------------------------
static void clearSequences(ProblemInstance& instance) {
    for (Node<Machine>* mNode = instance.machines.getHead();
         mNode; mNode = mNode->next) {
        mNode->data.sequence.clear();
    }
}


// --------------------------------------------------
// SPT - Shortest Processing Time
// (Basit başlangıç: job operasyon sırasını bozmadan makinelere dağıtır)
// --------------------------------------------------
void Heuristics::applySPT(ProblemInstance& instance) {
    clearSequences(instance);

    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;

        for (Node<Operation>* opNode = job.operations.getHead();
             opNode; opNode = opNode->next) {

            Operation& op = opNode->data;

            Machine* machine = instance.findMachine(op.machineId);
            if (!machine) return; // instance bozuksa sessizce geçmeyelim

            machine->sequence.pushBack({job.id, op.index});
        }
    }
}

// --------------------------------------------------
// LJF - Longest Job First
// (En uzun toplam süreli job'u önce makinelere yerleştir, sonra diğerleri)
// --------------------------------------------------
void Heuristics::applyLJF(ProblemInstance& instance) {
    clearSequences(instance);

    // 1) En uzun işi bul
    Job* bestJob = nullptr;
    int bestTotal = -1;

    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;
        int total = job.totalProcessingTime();

        if (total > bestTotal) {
            bestTotal = total;
            bestJob = &job;
        }
    }

    // Hiç job yoksa çık
    if (!bestJob) return;

    // 2) Önce bestJob'un operasyonlarını ekle
    for (Node<Operation>* opNode = bestJob->operations.getHead();
         opNode; opNode = opNode->next) {

        Operation& op = opNode->data;

        Machine* machine = instance.findMachine(op.machineId);
        if (!machine) return;

        machine->sequence.pushBack({bestJob->id, op.index});
    }

    // 3) Sonra diğer job'ların operasyonlarını ekle
    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;
        if (&job == bestJob) continue;

        for (Node<Operation>* opNode = job.operations.getHead();
             opNode; opNode = opNode->next) {

            Operation& op = opNode->data;

            Machine* machine = instance.findMachine(op.machineId);
            if (!machine) return;

            machine->sequence.pushBack({job.id, op.index});
        }
    }
}

// --------------------------------------------------
// Random heuristic (baseline)
// (STL kullanmadan "tam random" zor; baseline olarak job sırası yeterli)
// --------------------------------------------------
void Heuristics::applyRandom(ProblemInstance& instance) {
    clearSequences(instance);

    // Basit baseline: mevcut job sırasıyla ekle
    // İstersen daha sonra LinkedList üzerinde rastgele swap da ekleriz.
    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;

        for (Node<Operation>* opNode = job.operations.getHead();
             opNode; opNode = opNode->next) {

            Operation& op = opNode->data;

            Machine* machine = instance.findMachine(op.machineId);
            if (!machine) return;

            machine->sequence.pushBack({job.id, op.index});
        }
    }
}

void Heuristics::applyFeasible(ProblemInstance& instance) {
    // Önce tüm makine sequence'larını temizle
    for (Node<Machine>* mNode = instance.machines.getHead();
         mNode; mNode = mNode->next) {
        mNode->data.sequence.clear();
    }

    // Job sırasını BOZMADAN ilerle
    for (Node<Job>* jNode = instance.jobs.getHead();
         jNode; jNode = jNode->next) {

        Job& job = jNode->data;

        for (Node<Operation>* opNode = job.operations.getHead();
             opNode; opNode = opNode->next) {

            Operation& op = opNode->data;

            Machine* machine = instance.findMachine(op.machineId);
            if (!machine) continue; // teoride olmaz

            machine->sequence.pushBack(
                OpKey{job.id, op.index}
            );
        }
    }
}