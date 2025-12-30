#include "interface.h"
#include "player.h"

void interface::setInterface(){
    time_for_change = 0; // Initialize time for change to 0
    cout << "Enter time for each animation (s): ";
    cin >> time_for_change; // Get the time for each turn from the user
    clearScreen();
}

void interface::displayLogo(){
    cout<<" .',;;;,.         .,;;;;,.    .',,,,,'...           .','..         .',,,,''...      .',,,,,'...      .''..        .',,,,,,,,,.             "<<endl;
    cout<<" 'oOKKKKKK0c.    .:x0KKKKKK0d. .oKKK000000ko,        ,kKKK0l.       .oKKK000000kc.   .l0KK000000kl.    :0K0:        :0KKKKKKKKKo.          "<<endl;
    cout<<".xXXkc,',:l:    ;kKXOo;,',:lo' .xXXKo'',ckXXO;      .dKKOKXO:       .dXX0l'';o0XKd.  .dXX0c'',lOXXk'   cKXKc        cKXKd;;;;;,.           "<<endl;
    cout<<",OXXx'         ,OXXO;          .xXX0:    cKXKc     .lKKd;dKXk,      .dXXO,   'kXXx.  .dXXO,   .dXXO,   cKXKc        cKXKc                  "<<endl;
    cout<<".dKXKOdc'.    .lKXKl           .xXXKc...;kXKk,     ;0XO; 'kXKd.     .dXX0l,,:d0Kx,   .dXX0l,,;oOKk;    cKXKc        cKXKd;,,,,.            "<<endl;
    cout<<" .;dOKXXKko,. .oXX0;           .xXXX0OO0KKkl.     .xXKl.  :0X0c     .dXXXK00KKXKx;.  .dXXXK00KKK0x;.   cKXKc        cKXXK00000o.           "<<endl;
    cout<<"    .,cd0XX0c..oXX0:           .xXXKxcokKKk:.    .oKX0c''':kXXO;    .dXX0c.'';dKXKo. .dXX0c'.';o0XKd.  cKXKc        cKXKo'.....            "<<endl;
    cout<<"        :0XXx. c0XXx'          .xXX0:  .oKX0c    c0XXK00000KKXXx:.  .dXXO,    .xXXk' .dXXO,    .dXX0;  cKXKc        cKXKc                  "<<endl;
    cout<<",l:'...'o0XKo. .lKXKk:....';c' .xXX0:   .dKXO:  'kXKd;''''',oKXKOc  .dXX0:...'lOXKd. .dXX0:....cOXXx'  cKXKo'.....  cKXKo'......           "<<endl;
    cout<<":0K0OOO0KKkc.   .:x0KK0OO0KKk, .dXX0:    'xKXO,.oKXx'       .dKXXO; .oXXK0OOO0K0kc.  .oKXK0OkO0K0kl'   cKXXK00000d. :KXXK000000o.          "<<endl;
    cout<<".';:cllc:'.       ..;cclcc:,.   .;:;.     .;:;..,:;.         .;:::.  .::::::;;,..     .;::::::;,..     .;::::::::,. .;:::::::::'           "<<endl;
}

void interface::organizeLogo(){
    clearScreen();
    setInterface(); 
    addEndlines(5);
    addSpaces(69);
    cout<<"Ireneusz Szuba"<<endl;
    this_thread::sleep_for(chrono::seconds(time_for_change));
    clearScreen();
    addEndlines(5);
    addSpaces(60);
    cout<<"presents..."<<endl;
    this_thread::sleep_for(chrono::seconds(time_for_change));
    clearScreen();
    displayLogo();
    this_thread::sleep_for(chrono::seconds(time_for_change));
    clearScreen();
}

void interface::addEndlines(int number_of_lines)
{
    for (int i = 0; i < number_of_lines; ++i) {
        cout << endl;
    }
}

void interface::addSpaces(int number_of_spaces) {
    for (int i = 0; i < number_of_spaces; ++i) {
        cout << " ";
    }
}

void interface::displayHelp() {
    const string col1 = getColor1();
    const string col2 = getColor2();
    const string ret = removeColor();
    cout << col1 << "Available commands:" << endl;
    cout << col2 << "REMARK: All fields <\"word\"> have to be inputed as \"word\" or \"WORD\" in order to function properly" << endl;
    cout << col1 << "PW/placeword <\"word\"> <x> <y> <direction (h/v)> - Place a word on the board" << col2 << " ex: pw \"holm\" 8 8 h" << endl;
    cout << col1 <<"CM/checkmultiplayer <x> <y> - Check multiplier at position (x, y)" << col2 << " ex: cm 2 2" << endl;
    cout << col1 <<"CL/changeletter <\"word\"> - Change letters in your rack"<< col2 << " ex: cl \"xyz\"" << endl;
    cout << col1 <<"DL/displayletters - Display letters in the bag again (Notice how in each turn letters are being deleted and restarted in the next turn,  after executing \"exit\" that is done purposefully)"<< col2 << " ex: dl" << endl;
    cout << col1 <<"XX - Example command" << endl;
    cout << "H/help - Display this help message" << endl;
    cout << "CID/checkindictionary <\"word\"> - Check if the word is in the dictionary" << col2 << " ex: cid \"sn iruhtol h\", max 2 spaces 2*26*26=676 times bin-search!, the reverse of the word is also checked" << endl;
    cout << col1 <<"CLEAR - Reload the screen" << endl;
    cout << col1 << "EXIT - Exit the turn" << endl;
    cout << ret;
}

const string interface::getColor1() {
    return OUTPUT_COL1;
}

const string interface::getColor2() {
    return OUTPUT_COL2;
}

const string interface::removeColor(){
    return RES;
}