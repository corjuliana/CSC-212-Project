#include "song.h"
#include "playlist_Generator.h"
#include <random>
#include <algorithm>
#include <vector>
#include <unordered_set>


// outputs playlists selected mins long
std::vector<Song> Playlist_Generator::generateByDuration(const std::unordered_set<int>& candidateIDs, const std::vector<Song>& All_songs, int selected_duration){

    //stores generated playlists and candidate IDs
    std::vector<Song> playlist;
    std::vector<Song> bestPlaylist;
    std::vector<int> availableIds;

    if(selected_duration <=0){
        return playlist;
    }

    // convert selected mins into miliseconds 
    long long targetDuration = static_cast<long long>(selected_duration)* 60000;

    // allowed 10% diff from selected duration - but abs max is 5 mins = 300000
    long long allowedDifference = targetDuration / 10;

    if (allowedDifference > 300000){
        allowedDifference = 300000;
    }

    // Maximum playlist duration limit
    long long maxDuration = targetDuration + allowedDifference;

    // tracks current and closest difference
    long long currentDuration = 0;
    long long bestDifference = targetDuration;


     // verifying song candidates are valud
    for (int id : candidateIDs)
    {   if(id >= 0 && static_cast<size_t>(id)<All_songs.size() && All_songs[id].id==id){
        availableIds.push_back(id); 
        }
    }

    // Randomize song ID order
    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(availableIds.begin(), availableIds.end(), gen);


    
     for (int id : availableIds){
        const Song& song = All_songs[id];

        // skips invalid songs
        if (song.durationMS <= 0){
            continue;
        }

        // adds songs that fit within the max duration
        if (currentDuration + song.durationMS <= maxDuration){
            playlist.push_back(song);
            currentDuration += song.durationMS;

        // Calculate how far we are from the requested duration
            long long difference;

            if (currentDuration > targetDuration){
                difference = currentDuration - targetDuration;}

            else{
                difference = targetDuration - currentDuration;}

            // saves best playlist 
            if (difference < bestDifference)
            {
                bestDifference = difference;
                bestPlaylist = playlist;
            }

            // stops if target duration reached
            if (currentDuration == targetDuration)
            {
                break;
            }
        }
    }

    return bestPlaylist;

}



// outputs playlist n songs long
std::vector<Song> Playlist_Generator::generateByCount(const std::unordered_set<int>& candidateIDs, const std::vector<Song>& All_songs, int song_Max){
    
    // stores generated playlist
    std::vector<Song> playlist;
    // stores candidate IDs
    std::vector<int> availableIds;

    if(song_Max<=0){
        return playlist;
    }
    
    // verifying song candidates are valud
    for (int id : candidateIDs)
    { if(id >= 0 && static_cast<size_t>(id)<All_songs.size() && All_songs[id].id==id){
        availableIds.push_back(id);

    }
}
    // randomizes songID order

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(availableIds.begin(),availableIds.end(), gen);

    //select songs until max song cap reached
     for (int id : availableIds){
         if(playlist.size() >= static_cast<size_t>(song_Max)){
            break;
        }

        playlist.push_back(All_songs[id]);
    }

    return playlist;
}



           