#include "testPlaylist.h"
#include "filterMenu.h"
#include <iostream>

// Tests creating and editing filter groups
void testFilterMenu()
{
    PlaylistFilters filters = filterMenu();

    std::cout << "\n===== FILTER MENU TEST RESULTS =====\n";

    std::cout << "Total groups: "
              << filters.groups.size() << "\n";

    for (int i = 0; i < static_cast<int>(filters.groups.size()); i++)
    {
        std::cout << "Group " << i + 1 << ": ";

        for (const Filter& filter : filters.groups[i].filters)
        {
            std::cout << filter.name << " ";
        }

        std::cout << "\n";
    }

    std::cout << "Total exclusions: "
              << filters.exclusions.size() << "\n";
}