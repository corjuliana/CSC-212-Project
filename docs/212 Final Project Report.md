Group Julia Cortez, Ashley Vargas  
CSC-212  
Final Project Report

**Our Problem**   
Our project focuses on assisting with playlist generation using large music datasets. When there are thousands of songs available, finding songs that match multiple user preferences can become inefficient. Most playlist generators within music apps don’t often take user preferences for a playlist into account. We wished that most programs had a method for us to more personally create a playlist with our preferences, and give us a greater sense of personality within creating said playlists. So, we built a playlist generator, focussing on taking in preferences from a user and creating a playlist based off of those preferences, fairly quickly and efficiently. This allowed us to feel more personal with our own playlist generation, and get more of what we want out of a generated playlist. We want users to be able to input preferences for their playlist, including genres, artists, songs, etc, as well as be able to exclude said tags when searching for songs.

**Design**   
Our data structure of choice for this project was the inverted index. It starts with a user inputting what kinds of songs or preferences they have for a playlist they wish to have generated. The generator looks at tags for songs before looking at other aspects of a song, lining up with a song’s index within the music data set, as opposed to looking through each individual song for songs that match a tag. It then goes to exclude songs with matching tags set to be excluded by the user, and outputs a playlist. From there, the playlist is shown on the program’s UI, and can be looked through for songs or ideas for songs within the playlist the user wishes to generate. 

**Key Operations**:  
The overall program for the inverted index was broken down into several functions, each having their own uses and implementations. Said functions being:

- Normalize: makes all text and data lowercase and spaced equally so as to not accidentally count songs as having “new” tags, or as a new song all together.  
- buildIndex: Normalizes the data set, looks through and builds the indexes.  
- getSongsByTag: Takes in a tag, and looks for songs with the same tag.  
- getSongsByArtist: Takes in an artist, and looks for songs with the same artist.  
- Intersect: Intersects and keeps songs that only satisfy all the inputted criteria.  
- unionSets: Keeps songs that satisfy some of the inputted criterias.  
- Difference: removes excluded tags, artists, songs, etc.

Each function has its own place and usage within our program, but overall goes to make a decent playlist using our user preferences.

**Analysis — time and space complexity of the main operations.**

- The time and space complexity of normalize is roughly O(n).   
- The time and space complexity of buildindex is O(n).  
- The time and space complexity of getting songs by tags and artists is O(n).  
- The time and space complexity of intersect and unionSets interestingly is also O(n).  
- The time and space complexity of difference is O(n).

For both the time complexity on all our functions, the worst case also interestingly becomes O(${n}^{2}$), while our space complexity stays at O(n) for all of our functions even in the worst case.

**Evaluation — experiments against the baseline.**  
To compare with, we had a base case of a linear search algorithm doing the same job as our program. We split linear search into 3 main functions for the sake of simplicity:

- The time and space complexity of normalizing is O(n)  
- The time and space complexity of doing a linear search winds up being O(n)  
- Adding songs takes up O(n) time and space complexity.

	In the worst case, the space complexity goes unchanged, staying equally at O(n) while the time complexity continues to go upwards to O(${n}^{2}$) except for adding the songs to the playlist which goes widely unchanged.  
Interestingly between both versions, while at a glance they do roughly the same job at the same times in terms of time complexities in both the average and worst cases, we have to look towards what an actual implementation of these programs would look like. A linear search on average has only one way to go about making a playlist, by just taking songs and outputting them based on if they hold the same tags while going through every single song. When doing an inverted index, given the versatility to use different messages on average we stray further from the worst case of both programs for a much longer time. Whereas the closer we get to the worst case for both programs, the linear search is likely to reach the worst case well before our inverted index. Additionally, while a minor optimization, unlike the linear search, the inverted index also takes up the time it needs to already append these songs to a playlist, and thus becomes naturally a little quicker overall.  
One last thing that could be said is that a linear search in itself would be overall better for smaller datasets, whereas using a method such as the inverted index becomes a lot better when it becomes a larger data set. Each small optimization or method within it goes a lot longer than a program scanning each individual song in such a large set, and shows its strengths off much better within one.

**AI Usage — where AI tools were used, what they got wrong, and what you had to fix or reject.**  
	AI tools were very minimally used, as a framework to figure out the base case program to do a linear search out of curiosity given LLM usage was allowed. Using Visual Studio Code’s built in AI tool, it was asked to provide a generic framework and solution using a linear search for the playlist generator, yet the code itself was coded by humans.  
	One thing that AI got wrong right away was it consistently and insistently pushing to use tools we were unfamiliar with entirely. It also kept misunderstanding that we wanted just a simple linear search, trying to make every little optimization it could within its own reason. A lot of it wound up being rejected and coded over as it simply was not the vision for our project, and wound up not really making much of an impact in our own coding and crafting of our program.

**Contributions**  
Music Index \- Julia Cortez  
Song Reader \- Julia Cortez  
filterMenu \- Julia Cortez  
lin\_search \- Ashley Vargas  
playlistGenerator \- Julia Cortez  
songReader \- Julia Cortez  
Report \- Ashley Vargas  
Slides \- Ashley Vargas