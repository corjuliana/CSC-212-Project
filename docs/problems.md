ISSUES WHILE IMPLEMENTING PROGRAM

#11/16/2026 

EXPLICIT ISSUE:
Current dataset does not contain explicit/non-explicit information.
Status: In progress
Possible solutions:
Look for new csv file that matches the music Info.csv quality and contains explicit attribute
Worst case, scrap explicit requirement

-----------------------

#11/27/2026

TAG FORMATTING ISSUE:
Current dataset contains inconsistent tag and artist formatting (capitalization, commas, and spacing)
Status: In progress
Possible solutions:
- Normalize artist and tag text during indexing (convert to lowercase, remove leading/trailing spaces)
- Normalize user search input before lookups
- Provide search suggestions/autocomplete for improved accessibility

Worst case:
- Searches remain case-sensitive and require users to enter the exact tag or artist formatting stored in the dataset.

---------------------