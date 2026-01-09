#pragma once

#include "Models.h"

/**
 * Heuristics: Başlangıç çözümü üretmek için kullanılan sezgisel kurallar.
 *
 * Bu sınıf, her makine için işlem sıralarını (Machine.sequence)
 * farklı sezgilerle doldurur.
 */
class Heuristics {
public:
    /**
     * Shortest Processing Time (SPT)
     * Her makinede, süresi en kısa olan işlemleri öne alır.
     */
    static void applySPT(ProblemInstance& instance);

    /**
     * Longest Job First (LJF)
     * Toplam kalan süresi en büyük olan job'un işlemlerini öne alır.
     */
    static void applyLJF(ProblemInstance& instance);

    /**
     * Random heuristic
     * Baseline ve karşılaştırma için rastgele sıralama.
     */
    static void applyRandom(ProblemInstance& instance);

    static void applyFeasible(ProblemInstance& instance);
};