#include <vector>
#include <functional>

namespace merge_sort
{
    void mergeSort(std::vector<int> &array, size_t from = 0, size_t bound = -1)
    {
        std::vector<int> result(array.size());
        if ((int)bound < 0)
            bound = array.size();

        auto doMerge = [&array, &result](size_t from, size_t bound, size_t mid)
        {
            size_t i = from, j = mid, k = from;

            while (i < mid && j < bound)
                result[k++] = (array[i] <= array[j]) ? array[i++] : array[j++];
            while (i < mid)
                result[k++] = array[i++];
            while (j < bound)
                result[k++] = array[j++];
        };

        std::function<void(size_t, size_t)> doMergeSort = [&array, &result, &doMergeSort, &doMerge](size_t from, size_t bound)
        {
            size_t n = bound - from;
            if (n <= 1)
                return;

            int mid = from + n / 2;

            doMergeSort(from, mid);
            doMergeSort(mid, bound);
            doMerge(from, bound, mid);

            for (size_t i = from; i < bound; ++i)
            {
                array[i] = result[i];
            }
        };

        doMergeSort(from, bound);
    }

} // namespace merge_sort