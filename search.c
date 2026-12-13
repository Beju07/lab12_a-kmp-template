#include "search.h"

/* TODO 1: KMP-ийн DFA хүснэгтийг байгуул.
 *
 * Хүснэгт нь нэг хэмжээст массив: dfa[c*m+j]. Эхлээд 0 төлөвийн
 * шилжилтүүдийг тогтооно. Дараагийн төлөвүүдэд өмнөх мэдээллийг ашиглана.
 * Бүтэн match-ийн дараах restart төлөвийг мөн буцаах шаардлагатай.
 * Зорилт: O(256*m) хугацаа. Санах ойг дуудагч олгосон байна.
 */
void kmp_build_dfa(const unsigned char *pattern, size_t m, size_t *dfa,
                   size_t *restart)
{
    (void)pattern;
       for (size_t c = 0; c < KMP_ALPHABET; c++)
    {
        dfa[c * m] = 0;
    }
    dfa[(size_t)pattern[0] * m] = 1;

    /* Restart state */
    size_t X = 0;

    for (size_t j = 1; j < m; j++)
    {
        for (size_t c = 0; c < KMP_ALPHABET; c++)
        {
            dfa[c * m + j] = dfa[c * m + X];
        }

        dfa[(size_t)pattern[j] * m + j] = j;

        X = dfa[(size_t)pattern[j] * m + X];
    }

    *restart = X;
}

/* TODO 2: DFA ашиглан бүх олдцыг хай.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - DFA-ийн хэмжээг тооцохдоо size_t overflow-ийг шалгана.
 * - Текстийг зүүнээс баруун тийш нэг удаа уншина.
 * - Бүтэн match бүрт emit(start, context) дуудна; дараа нь restart
 *   төлөвөөс үргэлжлүүлж, давхцсан match-ийг алгасахгүй.
 * - Бүх буцах зам дээр өөрийн олгосон санах ойг чөлөөлнө.
 *
 * Бэлтгэл + хайлт: O(256*m+n), emit-ийн өөрийн ажлыг оруулаагүй.
 * Нэмэлт санах ой: O(256*m).
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
if (m == 0 || pattern == NULL ||
        emit == NULL || text == NULL)
    {
        return SEARCH_BAD_ARGUMENT;
    }
/
    if (n == 0 || m > n)
    {
        return SEARCH_OK;
    }
    /* DFA hemjee tootsohod overflow uushees sergiilne */
    if (m > SIZE_MAX / KMP_ALPHABET / sizeof(size_t))
    {
        return SEARCH_BAD_ARGUMENT;
    }

    size_t *dfa = malloc(KMP_ALPHABET * m * sizeof(size_t));

    if (dfa == NULL)
    {
        return SEARCH_NO_MEMORY;
    }

    /* DFA husnegt bolon restart state-iig baiguulna */
    size_t restart = 0;
    kmp_build_dfa(pattern, m, dfa, &restart);

    size_t j = 0;
    for (size_t i = 0; i < n; i++)
    {
        j = dfa[(size_t)text[i] * m + j];
        if (j >= m)
        {
            size_t position = i - m;
            if (emit(position, context) != 0)
            {
                free(dfa);
                return SEARCH_OUTPUT_ERROR;
            }
            j = 0;
        }
    }
    free(dfa);

    return SEARCH_OK;
}
