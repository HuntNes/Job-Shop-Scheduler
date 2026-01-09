#include "core/LocalSearch.h"
#include "core/ScheduleDecoder.h"
#include "core/FeasibilityChecker.h"
#include "core/MakespanCalculator.h"

#include <algorithm>

int LocalSearch::improve(ProblemInstance& instance, int maxIterations) {
    // Başlangıç çözümünü decode et
    Schedule dummy;
    ScheduleDecoder::decode(dummy, instance);

    int bestMakespan = MakespanCalculator::calculate(instance);

    for (int iter = 0; iter < maxIterations; ++iter) {
        bool improved = false;

        // Her makineyi dolaş
        for (Node<Machine>* mNode = instance.machines.getHead();
             mNode && !improved; mNode = mNode->next) {

            Machine& machine = mNode->data;

            Node<OpKey>* a = machine.sequence.getHead();
            if (!a || !a->next) continue;

            // Bitişik swap dene
            while (a && a->next) {
                Node<OpKey>* b = a->next;

                // Aynı job ise swap anlamsız
                if (a->data.jobId == b->data.jobId) {
                    a = a->next;
                    continue;
                }

                // SWAP
                std::swap(a->data, b->data);

                // Decode + Feasible + Makespan
                ScheduleDecoder::decode(dummy, instance);

                if (FeasibilityChecker::isValid(instance)) {
                    int m = MakespanCalculator::calculate(instance);
                    if (m < bestMakespan) {
                        bestMakespan = m;
                        improved = true;
                        break; // bu iterasyonu kabul et
                    }
                }

                // Geri al (revert)
                std::swap(a->data, b->data);
                ScheduleDecoder::decode(dummy, instance);

                a = a->next;
            }
        }

        if (!improved)
            break; // daha iyi swap yok
    }

    return bestMakespan;
}