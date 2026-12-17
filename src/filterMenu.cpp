#include "filterMenu.h"
#include <iostream>


// gets a valid menu choice, 0 means back
static int getMenuChoice(int maxChoice)
{
    int choice = -1;

    while (true)
    {
        std::cout << "Enter choice (0 to go back): ";
        std::cin >> choice;

        if (std::cin.eof())
        {
            return 0;
        }

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input.\n";
        }
        else if (choice >= 0 && choice <= maxChoice)
        {
            return choice;
        }
        else
        {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}


// gets a genre or artist filter from the user
static bool getFilter(Filter& newFilter)
{
    int type = 0;

    std::cout << "1. Genre/Tag\n";
    std::cout << "2. Artist\n";
    std::cout << "Choose what you'd like to add: ";
    std::cin >> type;

    // checks for invalid input
    if (std::cin.fail())
    {
        if (std::cin.eof()){

            return false;
        }

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Invalid input. Please enter 1 or 2.\n";
        return false;
    }

    if (type != 1 && type != 2)
    {
        std::cout << "Invalid filter type.\n";
        return false;
    }

    // saves whether filter is an artist
    newFilter.isArtist = (type == 2);

    // asks for filter name
    std::cout << "Enter genre or artist name: ";
    std::cin >> std::ws;

    if (!std::getline(std::cin, newFilter.name))
    {
        return false;
    }

    if (newFilter.name.empty())
    {
        std::cout << "Filter name cannot be empty.\n";
        return false;
    }

    return true;
}


// allows users to select playlist filters
PlaylistFilters filterMenu(){

    PlaylistFilters selectedFilters;
    int choice = 0;
    std::cout <<"\n ====== CUSTOMIZE YOUR PLAYLIST ======\n";
        // explain how playlist generator works
        std::cout<<"\nChoose the genres and artists you want in your playlist!\n"<< 
        "Add as many as you'd like or exclude ones you don't like.\n"<<
        "Want something more specific?\n"<<
        "For example, songs that are both Rock and Alternative?\n"<<
        "You can combine them using the Add requirement option!\n";


    while(choice!=6){


        // options
        std::cout<< "\n1. Add a genre or artist to my playlist\n";
        std::cout<< "2. Add another requirement\n";
        std::cout<< "3. Exclude a genre or artist\n";
        std::cout<< "4. View preferences\n";
        std::cout<< "5. Remove a preference\n";
        std::cout<< "6. Done\n";

        std::cout<< "Enter your choice: ";
        std::cin >> choice;

        if(std::cin.fail()){
            if(std::cin.eof()){
                break;
            }

            std::cin.clear();
            std::cin.ignore(1000,'\n');
            choice = 0;
            
        }

        switch(choice){
            case 1:
            {
                std::cout<<"\n===== NEW MUSIC PREFERENCE ======\n";
                std::cout<<"\nCreate a new preference for songs you'd like included.\n"<<
                "\nYou can add more requirements to this preference later.\n";

                FilterGroup newGroup;
                Filter newFilter;

                if(!getFilter(newFilter)){
                    break;
                }
                // adds filter to new group
                newGroup.filters.push_back(newFilter);

                // saves group
                selectedFilters.groups.push_back(newGroup);

                std::cout << "Preference group created!\n";
                break;  

            }

            case 2:{
                std::cout<< "\n====== ADD REQUIREMENT ======\n";
                std::cout<< "\n Choose which group's preference to update.\n";
                std::cout<< "\n Any new requirement must ALSO match the existing ones.\n";

                // checks if any groups exist
                if(selectedFilters.groups.empty()){
                    std::cout<< "No group preferences exist. Create a preference group first. \n";
                    break;
                }

                //displays existing groups
                for(int i=0; i<static_cast<int>(selectedFilters.groups.size()); i++){

                    std::cout<< "Group " << i+1 << ": ";

                    for(const Filter& filter: selectedFilters.groups[i].filters){
                        std::cout <<filter.name << " ";
                    }

                    std::cout << "\n";
                }

                // asks user which group to add to
                int groupNum = getMenuChoice(static_cast<int>(selectedFilters.groups.size()));

                if(groupNum==0){
                    break;
                }

                
                // get new filter
                Filter newFilter;

                if (!getFilter(newFilter)){
                    break;}

                // add filter to selected group
                selectedFilters.groups[groupNum - 1].filters.push_back(newFilter);

                std::cout << "Filter added to Group " << groupNum << "!\n";

                break;
   
            }

            case 3: {

             Filter excludedFilter;
             // get genre or artist to exclude

             if (!getFilter(excludedFilter)){
                break;}

             // save exclusion
             selectedFilters.exclusions.push_back(excludedFilter);

             std::cout << "Exclusion added!\n";

             break;
            }

            case 4: {
                
                std::cout << "\n====== CURRENT FILTERS ======\n";

                //displays all filter groups
                if(selectedFilters.groups.empty()){
                    std::cout<<"No filter groups selected.\n";
                }

                for(int i=0; i<static_cast<int>(selectedFilters.groups.size()); i++){
                    std::cout<<"Group " << i+1<< ": ";

                    const FilterGroup& group = selectedFilters.groups[i];

                    //displays filters with each group
                    for(int j=0; j<static_cast<int>(group.filters.size()); j++){
                        if(j>0){
                            std::cout<<" AND ";
                        }

                        if(group.filters[j].isArtist){
                            std::cout<<" [Artist] ";
                        }

                        else{
                            std::cout<<" [Tag] ";
                        }

                        std::cout<<group.filters[j].name;
                    }

                    std::cout<<"\n";
                }

                if (selectedFilters.groups.size() > 1){
                    std::cout << "Groups are combined using OR.\n";
                }

                //displays exclusions
                std::cout<< "\nExclusions: ";

                if(selectedFilters.exclusions.empty()){
                    std::cout<<"None";

                }
                else{
                    for (const Filter& filter : selectedFilters.exclusions){
                        if (filter.isArtist){
                            std::cout << "[Artist] ";}
                        else{
                            std::cout << "[Tag] ";}

                        std::cout << filter.name << " ";
                    }
                }

                std::cout<<"\n";
                break;

            }

            // remove filters
            case 5:{

                std::cout <<"\n ====== REMOVE FILTERS ======\n";
                std::cout <<"1. Remove filter from group\n";
                std::cout <<"2. Remove exclusion\n";
                std::cout <<"0. Back \n";
             

                int removeChoice = getMenuChoice(2);
                if(removeChoice==0){
                    break;
                }


                //remove filter from group
                if(removeChoice==1){

                    //check if any groups exist
                    if(selectedFilters.groups.empty()){
                        std::cout<<"No groups to remove filters from.\n";
                    }
                    else{
                        //displays available groups
                        for(int i=0; i<static_cast<int>(selectedFilters.groups.size()); i++){
                            std::cout<<i+1<<". Group "<< i+1 << "\n";

                        }

                        //asks user which group to modify
                        std::cout<< "Enter group number: ";
                        int groupNum =getMenuChoice(static_cast<int>(selectedFilters.groups.size()));

                        if(groupNum==0){
                            break;
                        }

                        // choice selected
                        else{
                            std::cout<<"Group " << groupNum << " selected.\n";

                            //get filters from the selected group
                            std::vector<Filter>& groupFilters = selectedFilters.groups[groupNum-1].filters;

                            //displays filters in the group
                            for(int i=0; i<static_cast<int>(groupFilters.size()); i++){
                                std::cout<<i+1 << ". "<< groupFilters[i].name << "\n";
                            }

                            //asks which filter to remove
                            int filterNum = getMenuChoice(static_cast<int>(groupFilters.size()));
                            if(filterNum==0){
                                break;
                            }


                            else{
                                //removes selected filter
                                groupFilters.erase(groupFilters.begin()+filterNum-1);

                                std::cout<< "Filter removed!\n";

                                //remove group if no filters remain
                                if(groupFilters.empty()){
                                    
                                    selectedFilters.groups.erase(selectedFilters.groups.begin()+groupNum-1);

                                    std::cout<<"Empty group removed. \n";
                                }

                               
                            }


                        }
                    }

                }
                //remove exclusion
                else if(removeChoice == 2){
                    //checks if there are exclusions
                    if(selectedFilters.exclusions.empty()){
                        std::cout<<"No exclusions to remove.\n";
                    }

                    else{
                        //displays current exclusions
                        for(int i=0; i< static_cast<int>(selectedFilters.exclusions.size()); i++){
                            std::cout<<i+1<< ". "<<selectedFilters.exclusions[i].name<<"\n";
                        }

                        //ask whch exclusion to remove
                        int exclusionNum=getMenuChoice(static_cast<int>(selectedFilters.exclusions.size()));
                        if(exclusionNum==0){
                            break;
                        }

                        else if(exclusionNum <1 || exclusionNum > static_cast<int>(selectedFilters.exclusions.size())){
                            std::cout<< "Exclusion does not exist.\n";
                        }
                        else{
                            //removes selected exclusion
                            selectedFilters.exclusions.erase(selectedFilters.exclusions.begin()+exclusionNum -1);
                            std::cout<<"Exclusion removed!\n";
                        }


                    }

                }

                else{
                    std::cout<<"Invalid choice. Please enter 1 or 2.\n";
                }

                break;


            }
 



            case 6:
                std::cout<< "Filters saved!\n";
                break;

            default:
                std::cout<<"Option not implemented yet.\n";
                break;

        }

    }

    return selectedFilters;
}