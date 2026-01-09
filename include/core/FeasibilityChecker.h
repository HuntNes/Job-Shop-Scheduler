#pragma once

#include "Models.h"

/**
 * FeasibilityChecker: Decode edilmiş bir çözümün uygulanabilir olup olmadığını doğrular.
 *
 * Kontroller:
 * - İş önceliği: Aynı işin işlemleri sıraya uymalı
 * - Makine kısıtı: Aynı makinede çakışan zaman aralıkları olmamalı
 * - Zaman tutarlılığı: start/end değerleri geçerli olmalı
 */
class FeasibilityChecker {
public:
    /**
     * Decode edilmiş bir problem örneğinin uygulanabilir olup olmadığını kontrol eder.
     *
     * @param instance operation start/end alanları dolu problem örneği
     * @return çözüm geçerliyse true, aksi halde false
     */
    static bool isValid(const ProblemInstance& instance);
};