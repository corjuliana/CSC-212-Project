#include "playlistUI.h"
#include <iostream>
#include <iomanip>



// displays generated playlist
void displayPlaylist(const std::vector<Song>& playlist){

    // if playlist is empty, it returns no songs
    if (playlist.empty()){
    std::cout << "No songs to display.\n";
    return; }
    long long total_duration = 0;

    std::cout<< "\n====== Your Playlist ======\n";

    for(int i=0; i< static_cast<int>(playlist.size()); i++){
        const Song& song = playlist[i];
        
        //convert song duration to min and ints
        int totalSeconds = song.durationMS / 1000;
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        std::cout << i + 1 << ". "
                  << song.name << " - "
                  << song.artist << " ("
                  << minutes << ":"
                  << std::setfill('0') << std::setw(2)
                  << seconds << ")"
                  <<std::setfill(' ')<< "\n";

        total_duration += song.durationMS;

    }

    // Display total playlist information
    long long playlistSeconds = total_duration / 1000;

    std::cout << "\nTotal songs: " << playlist.size() << "\n";

    std::cout << "Total duration: "
              << playlistSeconds / 60 << ":"
              << std::setw(2) << playlistSeconds % 60
              << std::setfill(' ') << "\n";

}


// playlist MENU
void playlistMenu(const std::vector<Song>& All_songs,MusicIndex& index){
    int choice = 0;


    while(choice!=3){
        std::cout<< "\n====== MUSIC PLAYLIST GENERATOR ======\n";
        std::cout<< "1. Generate playlist by duration"<<std::endl;
        std::cout<< "2. Generate playlist by number of songs"<<std::endl;
        std::cout<< "3. Exit \n";

        std::cout<<"Enter your choice: ";
        std::cin>>choice;

        // checks for invalid input
        if (std::cin.fail())
        {
            if (std::cin.eof())
            {
                break;
            }

            std::cin.clear();
            std::cin.ignore(1000, '\n');
            choice = 0;
        }

        switch(choice){

        case 1:
            std::cout << "Duration selected\n";
            break;

        case 2:
            std::cout<< "Song Count selected\n";
            break;
        
        case 3:
            std::cout<< "Goodbye!\n";
            break;

        default:
            std::cout<<"Invalid choice. Please try again.\n";
            break;
    }

    }

}


// gets a genre or artist filter from the user
static bool getFilter(Filter& newFilter)
{
    int type = 0;

    std::cout << "1. Genre/Tag\n";
    std::cout << "2. Artist\n";
    std::cout << "Choose filter type: ";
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

    while(choice!=6){

        std::cout <<"\n ====== PLAYLIST FILTERS ======\n";
        std::cout<< "1. Create a filter group\n";
        std::cout<< "2. Add filter to an existing group\n";
        std::cout<< "3. Add exclusion\n";
        std::cout<< "4. View selected filters\n";
        std::cout<< "5. Remove filters\n";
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
                FilterGroup newGroup;
                Filter newFilter;

                if(!getFilter(newFilter)){
                    break;
                }
                // adds filter to new group
                newGroup.filters.push_back(newFilter);

                // saves group
                selectedFilters.groups.push_back(newGroup);

                std::cout << "Group created!\n";
                break;  

            }

            case 2:{
                // checks if any groups exist
                if(selectedFilters.groups.empty()){
                    std::cout<< "No groups exist. Create a group first. \n";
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
                int groupNum = 0;

                std::cout << "Enter group number: ";
                std::cin >> groupNum;


                //checks for invalid input
                if(std::cin.fail()){
                    if(std::cin.eof()){
                        return selectedFilters;
                    }

                    std::cin.clear();
                    std::cin.ignore(1000, '\n');

                    std::cout << "Invalid group number. Please try again.\n";
                    break;
                }

                if(groupNum < 1 ||groupNum > static_cast<int>(selectedFilters.groups.size())){

                    std::cout << "Group does not exist.\n";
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
                
                std::cout << "n\====== CURRENT FILTERS ======\n";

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