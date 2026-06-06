#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
using namespace std;

bool usernamechek(string& filename , string& username , string& password);
bool passwordchek(string password);
void savePatient(string patientname);
void makelower(string& s);
int patienttype(string patientname);
bool findsymptoms(string patientname , string sympname );
string getvalue( string filename, string key);
void BloodPressure(string patientname);
void DrugInteraction(string patientname);
void bloodtype(string patientname , string& blood , string Rh);
void responseIn(string patientname);
int getGCS(string patientname);
void validvalue(int& a);
void donateblood(string patientname , string blood , string Rh);


int main()
{    
    cout << "_________________________________\n";
    cout << "**   WELCOM TO THE HASPITAL   **\n\n";   

    srand(time(0));       
    
    cout << "1. Patient\n2. Admin\n3. Visitor";
    cout << "\nselect user type ---> ";
    int usertype = 0;
    cin >> usertype;

    while(usertype < 1 || usertype > 3){
        cout << "select user type --->> ";
        cin >> usertype ;
    }

    cout << "Enter your Username---> ";
    string username = " ";
    cin >> username;

    string password = " ";

    if(usertype == 1)       //Patient
    {   
        string filename = "patient_usn.txt";
        string patientname;

        if( usernamechek(filename , username , password) ) {                                       //login patient
            patientname = filename;
            
            cout << "Username found.\nplease enter your password---> ";
            string pas = " ";
            cin >> pas;

            while(pas != password){
                cout << "Incorrect password. Please try again--->> ";
                cin >> pas;
            }

            cout << "\n--------------------------------------------------";
            cout << "\n*Login succesful. patente welcom to the system (;*";
        } 
        else {                                                                                     //sing up petient
            cout << "This username does not exist.\nPlease proceed to the sign-up process as a patient.";
            cout << "\n\nEnter your username--> ";
            cin >> username;

            cout << "Enter your password--> ";
            cin >> password;

            while( !passwordchek( password ) ){
                cout << "Invalid password. Please try again-->> ";
                cin >> password;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n>>Enter your first name: ";
            string fname;
            getline(cin , fname);
            makelower(fname);

            cout << ">>Enter your last name: ";
            string lname;
            getline(cin , lname);
            makelower(lname);

            patientname = fname + "_" + lname;

            ofstream file( "patient_usn.txt" , ios::app);
            file << username << "|" << password << "/" << patientname << endl;
            file.close();

            cout << "\n------------------------------------------------------";
            cout << "\n*Sing up successful. patiente Welcom to the system (;*";
        }
        
        savePatient( patientname );         //enter information

        int ptype = patienttype(patientname);       

        string key = "Age:";               //pationt Age
        string h = getvalue(patientname, key);
        int age = stoi(h);

        if(ptype == 1)                    //Emergency department
        {
            cout << "\n\n-------------------------------------------------------------------------------";
            cout << "\nBased on your symptoms, you have been admitted to the emergency department. ):";

            responseIn(patientname);         //E&V&M Response

            BloodPressure(patientname);      //Blood pressure calculation
            
            DrugInteraction(patientname);    //drug interaction
            
            string blood;
            string Rh;
            bloodtype(patientname , blood , Rh);          //blood type determination
            
            cout << "\n\nWould you like to donate blood?(Yes / No): ";      //donate blood
            string donate;
            cin >> donate;
            makelower(donate);
            if(donate == "yes"){
                donateblood(patientname , blood , Rh);
            }


            int GCS = getGCS(patientname);   //GCS calculation
            
            
            bool symp1 = findsymptoms(patientname , "severe bleeding");
            bool symp2 = findsymptoms(patientname , "concussion");
            bool symp3 = findsymptoms(patientname , "amputation" );
            bool symp4 = findsymptoms(patientname , "severe injury due to an accident" );
            bool symp5 = findsymptoms(patientname , "shortness of breath" );

            if(GCS < 13 || symp1 || symp2 || symp3 || symp4 || symp5 ){
                ofstream file("admitted.txt" , ios::app);
                file << patientname << endl;
                cout << "\n\nYou have been admitted. );";
            } else {
                ofstream file("discharged.txt" , ios::app);
                file << patientname << endl;
                cout << "\n\nYou have been discharged. (;";
            }

        }

        if(ptype == 2)                    //psychology department
        {
            cout << "\n\n-------------------------------------------------------------------------------";
            cout << "\nBased on your symptoms, you have been admitted to the psychology department. /:";
        
            cout << "\n\nPlease rate questions 1 to 4 based on the options below.";
        
            cout << "\n1. Does not apply to me at all";
            cout << "\n2. Applies to me to a small extent";
            cout << "\n3. Applies to me to a large extent";
            cout << "\n4.Applies to me completely";
         

            cout << "\n\n>>1. Questions about Anxiety:";

            cout << "\n\n1.worry too much about everyday things. --> ";
            int anxiety1 = 0;
            cin >> anxiety1;
            validvalue(anxiety1);
            anxiety1 = anxiety1 * 3;

            cout << "\n2.It matters a lot to me if someone is upset with me. --> ";
            int anxiety2 = 0;
            cin >> anxiety2;
            validvalue(anxiety2);
            anxiety2 = anxiety2 * 3;

            cout << "\n3.I feel anxious when talking to strangers. --> ";
            int anxiety3 = 0;
            cin >> anxiety3;
            validvalue(anxiety3);
            anxiety3 = anxiety3 * 3;

            
            cout <<"\n\n>>2. Questions about Depression:";

            cout << "\n\n1.I feel guilty or worthless. --> ";
            int depress1 = 0;
            cin >> depress1;
            validvalue(depress1);
            depress1 = depress1 * 4;

            cout << "\n2.I am often sad or depressed. --> ";
            int depress2 = 0;
            cin >> depress2;
            validvalue(depress2);
            depress2 = depress2 * 4;

            cout << "\n3.I am hopeless or hesitant about the future. --> ";
            int depress3 = 0;
            cin >> depress3;
            validvalue(depress3);
            depress3 = depress3 * 4;

            cout << "\n4.I blame myself too much. --> ";
            int depress4 = 0;
            cin >> depress4;
            validvalue(depress4);
            depress4 = depress4 * 4;


            cout << "\n\n>>3. Questions about Stress:";

            cout << "\n\n1.In difficult situations, I feel like I'm losing control. --> ";
            int stress1 = 0;
            cin >> stress1;
            validvalue(stress1);
            stress1 = stress1 * 2;

            cout << "\n2.I can't easily distance myself from stressful thoughts. --> ";
            int stress2 = 0;
            cin >> stress2;
            validvalue(stress2);
            stress2 = stress2 * 2;

            int anxiety = anxiety1 + anxiety2 + anxiety3;
            int depress = depress1 + depress2 + depress3 + depress4;
            int stress = stress1 + stress2;

            string ALevel;      
            string DLevel;
            string SLevel;
            
            //من برای این بخش بازه بندی جدید تعریف کردم

            if(anxiety < 20){       
                cout << "\n\nYour Anxiety level is assessed as Low.";
                ALevel = "Low";
            } else if(anxiety >= 30){
                cout << "\n\nYour Anxiety level is assessed as High.";
                ALevel = "High";
            } else {
                cout << "\n\nYour Anxiety level is assessed as Medium.";
                ALevel = "Medium";
            }


            if(depress < 36){
                cout << "\nYour Depression level is assessed as Low.";
                DLevel = "Low";
            } else if(depress >= 52){
                cout << "\nYour Depression level is assessed as High.";
                DLevel = "High";
            } else {
                cout << "\nYour Depression level is assessed as Medium.";
                DLevel = "Medium";
            }


            if(stress < 10){
                cout << "\nYour Stress level is assessed as Low.";
                SLevel = "Low";
            } else if(stress >= 14){
                cout << "\nYour Stress level is assessed as High.";
                SLevel = "High";
            } else {
                cout << "\nYour Stress level is assessed as Medium.";
                SLevel = "Medium";
            }

            ofstream file(patientname + ".txt" , ios::app);

            file << "Anxiety Level:" << ALevel << endl;
            file << "Depression Level:" << DLevel << endl;
            file << "Stress Level:" << SLevel << endl;

            file.close();
            
        }

        if(ptype == 3 && age <= 18 )      //pediatric department
        {
            cout << "\n\n-------------------------------------------------------------------------------";
            cout << "\nBased on your symptoms, you have been admitted to the pediatric department. |:";

            string w = getvalue(patientname , "Weight:");
            float weight = stoi(w);

            string h = getvalue(patientname , "Height:");
            float height = stoi(h);

            float h2 = height * height;
            float h3 = h2 / 10000;
            float BMI = weight / h3;

            cout << "\n\nyour BMI: " << BMI;

            ofstream file(patientname + ".txt" , ios::app);
            file << "BMI:" << BMI << endl;
            file.close();

        }
        
        
    }
    
    
    if(usertype == 2)       //Admin
    {
        string filename = "admin_usn.txt";

        if( usernamechek(filename , username , password) ) {                                    //login admin
            cout << "Username found.\nplease enter your password---> ";
            string pas = " ";
            cin >> pas;

            while(pas != password){
                cout << "Incorrect password. Please try again--->> ";
                cin >> pas;
            }

            cout << "\n------------------------------------------------";
            cout << "\n*Login succesful. admin welcom to the system (;*";
            
        }
        else {                                                                                  //sing up admin
            cout << "This username does not exist.\nPlease proceed to the sign-up process as a admin.";
            cout << "\n\nEnter your username--> ";
            cin >> username;

            cout << "Enter your password--> ";
            cin >> password;

            while( !passwordchek( password ) ){
                cout << "Invalid password. Please try again-->> ";
                cin >> password;
            }

            ofstream file(filename , ios::app);
            file << username << "|" << password << "/" << endl;

            cout << "\n---------------------------------------------------";
            cout << "\n*Sing up successful. admin Welcom to the system (;*";
        }

        int Quit = 0;

        while(Quit == 0)
        {
            int option = 0;

            cout << "\n\nWhat do you want to do?";

            cout << "\n1. View the list of hospitalized people.";
            cout << "\n2. View the list of discharged people. ";
            cout << "\n3. Add a patient's name to the list of hospitalized people. ";
            cout << "\n4. Add a patient's name to the list of discharged people.";
            cout << "\n5. Quet.";

            cout << "\n---->> ";
            cin >> option;

            if(option < 1 || option > 5){
                cout << "Enter a correct option-->> ";
                cin >> option;
            }

            if(option == 1)
            {
                ifstream file("admitted.txt");

                if (!file.is_open()) {
                    cout << "\nFile could not be opened\n";
                    return 0;
                }

                string line;
                while( getline(file , line) ){
                    cout << endl << line;
                }
                file.close();
            }

            if(option == 2)
            {
                ifstream file("discharged.txt");

                if (!file.is_open()) {
                    cout << "\nFile could not be opened.";
                    return 0;
                }

                string line;
                while( getline(file , line) ){
                    cout << endl << line;
                }
                file.close();                
            }

            if(option == 3)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\nPlease enter the patient's first name: ";
                string fname;
                getline(cin , fname);
                makelower(fname);

                cout << "Please enter the patient's last name: ";
                string lname;
                getline(cin , lname);
                makelower(lname);

                string patientname = fname + "_" + lname;

                ofstream file("admitted.txt" , ios::app);
                file << patientname;
                file.close();

                cout << "Added";
            }

            if(option == 4)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\n\nPlease enter the patient's first name: ";
                string fname;
                getline(cin , fname);
                makelower(fname);

                cout << "Please enter the patient's last name: ";
                string lname;
                getline(cin , lname);
                makelower(lname);

                string patientname = fname + "_" + lname;

                ofstream file("discharged.txt" , ios::app);
                file << patientname;
                file.close();

                cout << "Added";
            }

            if(option == 5)
            {
                cout << "\nGoodbye (;";
                Quit = 1;
            }

        }





    }


    if(usertype == 3)       //visitor
    {
        string filename = "visitor_usn.txt";

        if( usernamechek(filename , username , password) ) {                                   //login visitor
            cout << "Username found.\nplease enter your password---> ";
            string pas = " ";
            cin >> pas;

            while(pas != password){
                cout << "Incorrect password. Please try again--->> ";
                cin >> pas;
            }

            if(pas == password){
                cout << "\n--------------------------------------------------";
                cout << "\n*Login succesful. visitor welcom to the system (;*";
            }
        } 
        else {                                                                                 //sing up visitor
            cout << "This username does not exist.\nPlease proceed to the sign-up process as a visitor.";
            cout << "\n\nEnter your username--> ";
            cin >> username;

            cout << "Enter your password--> ";
            cin >> password;

            while( !passwordchek( password ) ){
                cout << "Invalid password. Please try again-->> ";
                cin >> password;
            }

            ofstream file(filename , ios::app);
            file << username << "|" << password << "/" << endl;

            cout << "\n-----------------------------------------------------";
            cout << "\n*Sing up successful. visitor Welcom to the system (;*";
        }

        time_t now = time(0);
        tm *ltime = localtime(&now);
        int time = ltime->tm_hour;

        if(time >= 9 && time < 18)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n\nPlease enter the patient's first name: ";
            string fname;
            getline(cin , fname);
            makelower(fname);

            cout << "Please enter the patient's last name: ";
            string lname;
            getline(cin , lname);
            makelower(lname);

            string patientname = fname + "_" + lname;

            ifstream file("admitted.txt");

            int a = 1;
            string line;
            while( getline(file , line) && a == 1 ){
                if(line.rfind(patientname , 0) == 0){
                    cout << "\nPatient found. You may visit now.";
                    a = 0;
                }
            }
            if(a == 1){
                cout << "\nthis patiente was not found in the system.";
            }
            
        } else {
            cout << "\n\nVisiting hours have ended. ):";
        }




    }

    return 0;
}

bool usernamechek(string& filename , string& username , string& password)       //check username
{
    ifstream file(filename);

    string line;
    while ( getline(file , line) ) {
        int pos1 = line.find('|');
        int pos2 = line.find('/');
        if (pos1 == string::npos){
            continue;
        }

        string fileUsername = line.substr(0, pos1);
        string filePassword = line.substr(pos1 + 1 , pos2 - (pos1 + 1));

        if (fileUsername == username) {
            password = filePassword;

            if(filename == "patient_usn.txt"){
                filename = line.substr(pos2 + 1);
            }

            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

bool passwordchek(string password)                                              //check password
{
    if( password.length() < 8 ){
        return false;
    }
    
    bool hasup = false;
    bool haslow = false;
    bool hasdigi = false;

    for(char a : password){
        if(isupper(a))
            hasup = true;
        else if(islower(a))
            haslow = true;
        else if(isdigit(a))
            hasdigi = true;
    }

    return hasup & haslow & hasdigi;
}

void savePatient(string patientname)                                            //saving patient information
{
    cout << "\n\nPleas answer questions to enter.\n\n";

    ofstream file( patientname + ".txt");
    string a;

    cout << ">> Enter your NationalID: ";
    cin >> a;
    file << "NationalID:" << a << endl;
    
    cout << ">> Enter your Gender (male or female): ";
    cin >> a;
    makelower(a);
    file << "Gender:" << a << endl;
    
    cout << ">> Enter your Age: ";
    cin >> a;
    file << "Age:" << a << endl;
    
    cout << ">> Enter your Weight (kg): ";
    cin >> a;
    file << "Weight:" << a << endl;

    cout << ">> Enter your Height (cm): ";
    cin >> a;
    file << "Height:" << a << endl;
    
    
    file << "Symptoms:";
    string symptomps;
    
    cout << "\n.Do you have symptomps? (Yes / No) --->> ";
    string choice;
    cin >> choice;
    makelower(choice);

    while( choice == "yes" )
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n>> Enter the name of your symptoms--->> ";
        getline(cin , symptomps);
        makelower(symptomps);

        file << symptomps << "|";
        
        cout << "Do you have other symptomps? (Yes / No) --->> ";
        cin >> choice;
        makelower(choice);
    }
    file << endl;
    cout << endl;


    file << "Prescription Drugs:";
    string prDrugs;

    cout << ".Do you have Prescription Drugs? (Yes / No) --->> ";
    cin >> choice;
    makelower(choice);
    
    while( choice == "yes" )
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n>> Enter the name of your Prescription Drugs--->> ";
        getline(cin , prDrugs);
        makelower(prDrugs);

        file << prDrugs << "|";
        
        cout << "Do you have other Prescription Drugs? (Yes / No) --->> ";
        cin >> choice;
        makelower(choice);
    }
    file << endl;

    file.close();
}

void makelower(string& s)                                                       //lowercase letters
{
    for(char &c : s){
        c = tolower((unsigned char)c);
    }
}

int patienttype(string patientname)                                             //type of patient
{
    string a = "severe bleeding";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "heart attack";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "concussion";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "amputation";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "severe injury due to an accident";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "burns";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "choking";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "shortness of breath";
    if( findsymptoms(patientname , a ) ){
        return 1;
    }

    a = "stress";
    if( findsymptoms(patientname , a ) ){
        return 2;
    }

    a = "anxiety";
    if( findsymptoms(patientname , a ) ){
        return 2;
    }

    return 3;
}

bool findsymptoms(string patientname , string sympname )                        //finding the symptoms
{
    ifstream file( patientname + ".txt" );

    if (!file.is_open()) {
        cout << "File could not be opened\n";
        return 1;
    }

    string line;
    while (getline(file, line)) {

        if ( line.rfind("Symptoms:", 0) == 0 ) 
        {
            if ( line.find(sympname) != string::npos ) {
                file.close();
                return true;
            } else {
                file.close();
                return false;
            }

        }
    }
    return false;

}

string getvalue(string filename , string key)                                   //obtain patient information
{
    ifstream file(filename + ".txt");

    string line;
    while (getline(file, line)) 
    {
        if (line.rfind(key, 0) == 0){
            return line.substr(key.length());
        }
    }

    return "";
}

void BloodPressure(string patientname)                                           //Blood pressure calculation
{
    cout << "\n\nWhat is your daily salt consumption?";
    cout << "\n1. Rarely (0 mg)";
    cout << "\n2. Sometimes (2 mg)";
    cout << "\n3. High (5 mg)";
    cout << "\n-->> ";

    int option = 0;
    cin >> option;

    string key = "Weight:";               //pationt Age
    string h = getvalue(patientname, key);
    int Weight = stoi(h);

    int SBP = Weight + 40 + option;

    ofstream file(patientname +".txt" , ios::app);
    file << "SBP:" << SBP << endl;
    file.close();
    cout << "your SBP : " << SBP;

}

void DrugInteraction(string patientname)                                         //drug interaction
{
    cout << "\n\nDo you take any painkillers? (Yes / No) --->> ";
    string choice;
    cin >> choice;
    makelower(choice);

    if(choice == "yes")
    {
        ifstream file(patientname + ".txt");

        string line;
        while(getline(file,line))
        {
            if( line.rfind("Prescription Drugs:", 0) == 0){
                if(line.find("warfarin") != string::npos){
                    cout << "You have a drug interaction. ):";
                } else {
                    cout << "You don't have a drug interaction.";
                }
            }
        }

    }
}

void bloodtype(string patientname , string& blood , string Rh)                   //blood type determination
{

    cout << "\n\nPlease enter the following information.\n";

    cout << "\n>> Father's blood group (A, B, AB, O): ";
    string fblood;
    cin >> fblood;

    cout << ">> Mother's blood group (A, B, AB, O): ";
    string mblood;
    cin >> mblood;


    cout << ">> Father's Rh factor (Positive / Negative): ";
    string frh;
    cin >> frh;
    makelower(frh);

    cout << ">> Mother's Rh factor (Positive / Negative): ";
    string mrh;
    cin >> mrh;
    makelower(mrh);


    if(fblood == "AB" && mblood == "AB"){
        blood = "AB";
    }

    if(fblood == "A" && mblood == "A"){
        blood = "A";
    }

    if(fblood == "B" && mblood == "B"){
        blood = "B";
    }

    if(fblood == "O" && mblood == "O"){
        blood = "O";
    }

    if(fblood == "O" && mblood != "O"){
        blood = mblood;
    }
    if(fblood != "O" && mblood == "O"){
        blood = fblood;
    }


    if(fblood == "A" && mblood == "B"){
        int b = rand() % 2;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
    }

    if(fblood == "B" && mblood == "A"){
        int b = rand() % 2;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
    }

    if(fblood == "AB" && mblood == "A"){
        int b = rand() % 3;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
        if(b == 2){
            blood = "AB";
        }
    }

    if(fblood == "AB" && mblood == "B"){
        int b = rand() % 3;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
        if(b == 2){
            blood = "AB";
        }
    }

    if(fblood == "A" && mblood == "AB"){
        int b = rand() % 3;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
        if(b == 2){
            blood = "AB";
        }
    }

    if(fblood == "B" && mblood == "AB"){
        int b = rand() % 3;
        if(b == 0){
            blood = "A";
        }
        if(b == 1){
            blood = "B";
        }
        if(b == 2){
            blood = "AB";
        }
    }

    if(frh == "negative" && mrh == "negative")
    {
        Rh = "negative";
    } else {

        int r = rand() % 2;

        if(r == 0){
            Rh = "positive";
        }
        if(r == 1){
            Rh = "negative";
        }
    }

    cout << "\nyour blood gruop: " << blood;
    cout << "\nyour Rh factor: " << Rh;

    ofstream file(patientname + ".txt" , ios::app);
    
    file << "blood:" << blood;
    if(Rh == "positive"){
        file << "+";
    } else {
        file << "-";
    }
    file << endl;

    file.close();
    
}

void responseIn(string patientname)                                              //E&V&M Response
{
    ofstream file(patientname + ".txt" , ios::app);

    int E = rand() % 6;
    file << "Eye Response:" << E << endl;
    
    int V = rand() % 6;
    file << "Verbal Response:" << V << endl;
    
    int M = rand() % 6;
    file << "Motor Response:" << M << endl;
    file.close();
}

int getGCS(string patientname)                                                  //GCS calculation
{
    int E;
    int V;
    int M;

    string eye;
    eye = getvalue(patientname , "Eye Response:");
    E = stoi(eye);

    string verbal;
    verbal = getvalue(patientname , "Verbal Response:");
    V = stoi(verbal);

    string motor;
    motor = getvalue(patientname , "Motor Response:");
    M = stoi(motor);

    int GCS = E + V + M;
    cout << "\n\nyour GCS: " << GCS;

    ofstream file(patientname + ".txt" , ios::app);
    file << "GCS:" << GCS;
    file.close();

    return GCS;
}

void validvalue(int& a)                                                         //valid value between 1 and 4
{
    while( a < 1 || a > 4 ){
        cout << "Please enter a valid value between 1 and 4. -->>";
        cin >> a;
    }
}

void donateblood(string patientname , string blood , string Rh)                 //blood donation
{
    ofstream file("blood_bank.txt" , ios::app);

    file << patientname << "|";

    file << blood;
    if(Rh == "positive"){
        file << "+";
    } else {
        file << "-";
    }
    file << "|";

    time_t now = time(0);
    tm *ltime = localtime(&now);
    file << ltime->tm_year << ":" << ltime->tm_mon << ":" << ltime->tm_mday;

    file << endl;
    file.close();

    ofstream bfile("bb_balance.txt" , ios::app);

    bfile << blood;
    if(Rh == "positive"){
        bfile << "+" << endl;
    } else {
        bfile << "-" << endl;
    }

    bfile.close();

}
