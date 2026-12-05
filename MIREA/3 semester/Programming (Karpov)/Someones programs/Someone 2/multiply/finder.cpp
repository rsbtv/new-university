#include "finder.h"

finder::finder()
{
    arr = nullptr;
    lenght = 0;
}

int* finder::find(int arr[], int lenght)
{
    int confidence = 0; // количество людей, не нашедших пары и оставшихся стоять
    int* candidate = nullptr; // последний человек, не нашедший пару --
    // возможно, его элемент встречается чаще всего

    // проходим по массиву и усаживаем пары с разными элементами
    for (int i = 0; i<lenght; i++)
    {

        // если до сих пор все сидят, то следующему пока придётся постоять
        if (confidence == 0) {
            candidate = arr+i;
            confidence++;
        }

        // иначе следующий либо садится с одним из стоящих,
        // либо будет стоять вместе с ними, если у него такой же элемент
        else if (*candidate == arr[i])
            confidence++;
        else
            confidence--;
    }

    return confidence > 0 ? candidate : nullptr;
}
