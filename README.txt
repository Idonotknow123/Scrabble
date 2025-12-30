Scrabble Command-Line Tool

This program allows you to play Scrabble from the command line. You can use different commands to interact with the game.
In order for the dictionary to function properly, the SORTED dictionary file dictionary.txt (default name) should be in the build folder. In this case an example one in given with other files and should be placed in the build folder created automatically by VS code after compilation.

Available commands:
- PW/placeword <"word"> <x> <y> <direction (h/v)> : Place a word on the board (ex: pw "holm" 8 8 h)
- CM/checkmultiplayer <x> <y> : Check multiplier at position (x, y) (ex: cm 2 2)
- CL/changeletter <"word"> : Change letters in your rack (ex: cl "xyz")
- DL/displayletters : Display letters in the bag again (ex: dl)
- XX : Example command to check if everything works
- H/help : Display available commands
- CID/checkindictionary <"word"> : Check if the word is in the dictionary (ex: cid "sn iruhtol h")
- CLEAR : Reload the screen
- EXIT : Exit the turn

How to use:
1. Run the program.
2. Enter data as the menu says.
3. When game starts use available commands depending on your intentions.
4. Enjoy playing Scrabble!