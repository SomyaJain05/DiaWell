// ╔══════════════════════════════════════════════════════════════════╗
// ║          DiaWell Clinical Management System                      ║
// ║          Hospital-Grade Diabetes Wellness Platform               ║
// ╚══════════════════════════════════════════════════════════════════╝

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <map>
#include <tuple>
#include <chrono>
#include <thread>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

using namespace std;

// ═══════════════════════════════════════════════════════════════════
// TERMINAL WIDTH & ANSI COLOR NAMESPACE
// ═══════════════════════════════════════════════════════════════════
const int TW = 72;

namespace C {
    const string R    = "\033[0m";
    const string B    = "\033[1m";
    const string DIM  = "\033[2m";
    const string IT   = "\033[3m";
    const string RED  = "\033[31m";
    const string GRN  = "\033[32m";
    const string YEL  = "\033[33m";
    const string BLU  = "\033[34m";
    const string MAG  = "\033[35m";
    const string CYN  = "\033[36m";
    const string WHT  = "\033[37m";
    const string bRED = "\033[91m";
    const string bGRN = "\033[92m";
    const string bYEL = "\033[93m";
    const string bBLU = "\033[94m";
    const string bMAG = "\033[95m";
    const string bCYN = "\033[96m";
    const string bWHT = "\033[97m";
    const string bgRED= "\033[41m";
    const string bgGRN= "\033[42m";
    const string bgYEL= "\033[43m";
    const string bgBLU= "\033[44m";
    const string bgMAG= "\033[45m";
    const string bgCYN= "\033[46m";
    const string bgBLK= "\033[40m";
    const string BLK  = "\033[30m";
}

// ═══════════════════════════════════════════════════════════════════
// STRING HELPERS
// ═══════════════════════════════════════════════════════════════════
string rep(const string& s, int n) {
    string r; for (int i=0;i<n;i++) r+=s; return r;
}
string center(const string& s, int w) {
    int pad = max(0,(w-(int)s.size())/2);
    int rpad = max(0,w-(int)s.size()-pad);
    return rep(" ",pad)+s+rep(" ",rpad);
}
string lpad(const string& s, int w) {
    if ((int)s.size()>=w) return s.substr(0,w);
    return s+rep(" ",w-(int)s.size());
}

// ═══════════════════════════════════════════════════════════════════
// TIME UTILITIES
// ═══════════════════════════════════════════════════════════════════
string getCurrentDate() {
    time_t now=time(0); tm* t=localtime(&now);
    char buf[12]; strftime(buf,sizeof(buf),"%Y-%m-%d",t); return buf;
}
string getCurrentTime() {
    time_t now=time(0); tm* t=localtime(&now);
    char buf[12]; strftime(buf,sizeof(buf),"%I:%M %p",t); return buf;
}
string getTimestamp() { return getCurrentDate()+" "+getCurrentTime(); }

// ═══════════════════════════════════════════════════════════════════
// BOX DRAWING UI PRIMITIVES
// ═══════════════════════════════════════════════════════════════════
void boxTop(const string& col=C::bCYN) {
    cout<<col<<"╔"<<rep("═",TW-2)<<"╗"<<C::R<<"\n";
}
void boxBot(const string& col=C::bCYN) {
    cout<<col<<"╚"<<rep("═",TW-2)<<"╝"<<C::R<<"\n";
}
void boxMid(const string& col=C::bCYN) {
    cout<<col<<"╠"<<rep("═",TW-2)<<"╣"<<C::R<<"\n";
}
void boxEmpty(const string& col=C::bCYN) {
    cout<<col<<"║"<<rep(" ",TW-2)<<"║"<<C::R<<"\n";
}
void boxRow(const string& content, const string& fc=C::bCYN, const string& tc=C::WHT) {
    string s=lpad(content,TW-4);
    cout<<fc<<"║ "<<C::R<<tc<<s<<C::R<<fc<<" ║"<<C::R<<"\n";
}
void boxRowRaw(const string& content, const string& fc=C::bCYN) {
    cout<<fc<<"║ "<<C::R<<content<<fc<<" ║"<<C::R<<"\n";
}

void panelHeader(const string& title, const string& sub="", const string& col=C::bCYN) {
    cout<<"\n"; boxTop(col);
    string ct=center(title,TW-4);
    cout<<col<<"║ "<<C::R<<C::B<<col<<ct<<C::R<<col<<" ║"<<C::R<<"\n";
    if (!sub.empty()) {
        string cs=center(sub,TW-4);
        cout<<col<<"║ "<<C::R<<C::DIM<<C::WHT<<cs<<C::R<<col<<" ║"<<C::R<<"\n";
    }
    boxMid(col);
}
void panelFooter(const string& col=C::bCYN) { boxBot(col); }

void sectionTitle(const string& t, const string& icon="▸", const string& col=C::bCYN) {
    boxMid(col);
    string s=" "+icon+"  "+t;
    cout<<col<<"║ "<<C::R<<C::B<<col<<lpad(s,TW-4)<<C::R<<col<<" ║"<<C::R<<"\n";
    boxMid(col);
}

// ═══════════════════════════════════════════════════════════════════
// BADGES & BARS
// ═══════════════════════════════════════════════════════════════════
string badge(const string& l,const string& bg,const string& fg=C::bWHT){
    return bg+fg+C::B+" "+l+" "+C::R;
}
string badgeCrit(const string& s){return badge(s,C::bgRED);}
string badgeHigh(const string& s){return badge(s,C::bgYEL,C::BLK);}
string badgeOK  (const string& s){return badge(s,C::bgGRN,C::BLK);}
string badgeInfo(const string& s){return badge(s,C::bgBLU);}

string progressBar(double pct,int w=30,const string& fc=C::bGRN) {
    if(pct<0)pct=0; if(pct>100)pct=100;
    int f=(int)(pct/100.0*w);
    return fc+rep("█",f)+C::DIM+rep("░",w-f)+C::R;
}

// ═══════════════════════════════════════════════════════════════════
// KV ROW & TABLE HELPERS
// ═══════════════════════════════════════════════════════════════════
void kvRow(const string& key,const string& val,const string& unit="",
           const string& vc=C::bYEL,const string& fc=C::bCYN) {
    string k=lpad(key,28);
    string v=val+(unit.empty()?"":" "+unit);
    boxRowRaw(C::WHT+k+C::R+vc+C::B+v+C::R,fc);
}

void tableHeader(const vector<pair<string,int>>& cols,const string& fc=C::bCYN) {
    string top=fc+"  ┌";
    for(size_t i=0;i<cols.size();i++){top+=rep("─",cols[i].second+2);top+=(i+1<cols.size())?"┬":"┐";}
    cout<<top<<C::R<<"\n";
    cout<<fc<<"  │"<<C::R;
    for(auto& c:cols) cout<<C::B<<C::bCYN<<" "<<lpad(center(c.first,c.second),c.second)<<" "<<C::R<<fc<<"│"<<C::R;
    cout<<"\n";
    string sep=fc+"  ├";
    for(size_t i=0;i<cols.size();i++){sep+=rep("─",cols[i].second+2);sep+=(i+1<cols.size())?"┼":"┤";}
    cout<<sep<<C::R<<"\n";
}
void tableRow(const vector<pair<string,int>>& cols,const vector<string>& vals,
              const string& rc=C::WHT,const string& fc=C::bCYN) {
    cout<<fc<<"  │"<<C::R;
    for(size_t i=0;i<cols.size()&&i<vals.size();i++)
        cout<<rc<<" "<<lpad(vals[i],cols[i].second)<<" "<<C::R<<fc<<"│"<<C::R;
    cout<<"\n";
}
void tableFooter(const vector<pair<string,int>>& cols,const string& fc=C::bCYN) {
    string bot=fc+"  └";
    for(size_t i=0;i<cols.size();i++){bot+=rep("─",cols[i].second+2);bot+=(i+1<cols.size())?"┴":"┘";}
    cout<<bot<<C::R<<"\n";
}

// ═══════════════════════════════════════════════════════════════════
// ALERT BANNER & PROMPT
// ═══════════════════════════════════════════════════════════════════
void alertBanner(const string& level,const string& msg) {
    string bg,icon;
    if(level=="CRITICAL"){bg=C::bgRED; icon="🚨";}
    else if(level=="WARNING"){bg=C::bgYEL; icon="⚠ ";}
    else if(level=="INFO"){bg=C::bgBLU; icon="ℹ ";}
    else{bg=C::bgGRN; icon="✔ ";}
    string fg=(level=="WARNING")?C::B+C::BLK:C::B+C::bWHT;
    cout<<"\n"<<bg<<fg<<"  "<<icon<<"  "<<lpad(level+" — "+msg,TW-8)<<"  "<<C::R<<"\n\n";
}

void menuItem(const string& key,const string& label,const string& desc="",const string& col=C::bCYN) {
    string k=col+C::B+"  ["+key+"]"+C::R;
    string l=C::bWHT+C::B+" "+label+C::R;
    string d=desc.empty()?"":C::DIM+C::WHT+"  — "+desc+C::R;
    cout<<k<<l<<d<<"\n";
}

void prompt(const string& label,bool nl=false) {
    if(nl) cout<<"\n";
    cout<<C::bCYN<<"  ◆ "<<C::bWHT<<label<<C::R<<" ";
}

// ═══════════════════════════════════════════════════════════════════
// SPINNER
// ═══════════════════════════════════════════════════════════════════
void spinnerDelay(const string& msg,int ms=500) {
    const string frames[]={"⠋","⠙","⠹","⠸","⠼","⠴","⠦","⠧","⠇","⠏"};
    int steps=ms/80;
    cout<<C::bCYN;
    for(int i=0;i<steps;i++){
        cout<<"\r  "<<frames[i%10]<<"  "<<msg<<"   "<<flush;
        this_thread::sleep_for(chrono::milliseconds(80));
    }
    cout<<"\r"<<rep(" ",TW)<<"\r"<<C::R;
}

// ═══════════════════════════════════════════════════════════════════
// HIDDEN PASSWORD
// ═══════════════════════════════════════════════════════════════════
string getHiddenPassword(const string& label="Password") {
    prompt(label+": ");
    string pw;
#ifdef _WIN32
    char ch;
    while((ch=_getch())!='\r'){
        if(ch=='\b'){if(!pw.empty()){pw.pop_back();cout<<"\b \b";}}
        else{pw+=ch;cout<<'*';}
    } cout<<"\n";
#else
    struct termios oldt,newt;
    tcgetattr(STDIN_FILENO,&oldt); newt=oldt;
    newt.c_lflag&=~(ECHO); tcsetattr(STDIN_FILENO,TCSANOW,&newt);
    char ch;
    while(read(STDIN_FILENO,&ch,1)&&ch!='\n'){
        if(ch==127||ch=='\b'){if(!pw.empty()){pw.pop_back();cout<<"\b \b"<<flush;}}
        else{pw+=ch;cout<<'*'<<flush;}
    }
    tcsetattr(STDIN_FILENO,TCSANOW,&oldt); cout<<"\n";
#endif
    return pw;
}

string pwStrength(const string& p){
    int s=0;
    if(p.size()>=8)s++;if(p.size()>=12)s++;
    for(char c:p){if(isupper(c)){s++;break;}}
    for(char c:p){if(isdigit(c)){s++;break;}}
    for(char c:p){if(!isalnum(c)){s++;break;}}
    if(s<=1)return C::bRED+"WEAK"+C::R;
    if(s<=3)return C::bYEL+"FAIR"+C::R;
    return C::bGRN+"STRONG"+C::R;
}

// ═══════════════════════════════════════════════════════════════════
// CONSTANTS & AUDIT LOGGER
// ═══════════════════════════════════════════════════════════════════
const string ADMIN_USER="admin";
const string ADMIN_PASS="admin";
const string AUDIT_FILE="audit_log.csv";

void auditLog(const string& user,const string& action){
    ofstream f(AUDIT_FILE,ios::app);
    if(f.is_open()){f<<getTimestamp()<<","<<user<<","<<action<<"\n";f.close();}
}

// ═══════════════════════════════════════════════════════════════════
// USER MANAGER
// ═══════════════════════════════════════════════════════════════════
class UserManager {
public:
    int loginUser(const string& u,const string& p){
        if(u==ADMIN_USER&&p==ADMIN_PASS)return 2;
        ifstream f("users.csv");
        if(!f.is_open()){alertBanner("WARNING","No users registered yet.");return 0;}
        string line,su,sp;
        while(getline(f,line)){
            stringstream ss(line);getline(ss,su,',');getline(ss,sp,',');
            if(su==u&&sp==p){f.close();return 1;}
        }
        f.close();alertBanner("CRITICAL","Incorrect username or password.");return 0;
    }

    bool registerUser(const string& u,const string& p){
        if(u==ADMIN_USER){alertBanner("WARNING","Username is reserved.");return false;}
        if((int)p.size()<6){alertBanner("WARNING","Password must be at least 6 characters.");return false;}
        ifstream inF("users.csv");string line,su;
        if(inF.is_open()){
            while(getline(inF,line)){
                stringstream ss(line);getline(ss,su,',');
                if(su==u){alertBanner("WARNING","Username already taken.");inF.close();return false;}
            }inF.close();
        }
        ofstream outF("users.csv",ios::app);
        if(!outF.is_open()){alertBanner("CRITICAL","Cannot open database.");return false;}
        outF<<u<<","<<p<<"\n";outF.close();
        auditLog("SYSTEM","Registered: "+u);
        alertBanner("OK","Registration successful! You may now log in.");return true;
    }

    bool deleteUser(const string& target){
        ifstream inF("users.csv");
        if(!inF.is_open()){alertBanner("CRITICAL","Database not found.");return false;}
        vector<string> lines;string line;bool found=false;
        while(getline(inF,line)){
            stringstream ss(line);string u;getline(ss,u,',');
            if(u==target){found=true;continue;}lines.push_back(line);
        }inF.close();
        if(!found){alertBanner("WARNING","User not found.");return false;}
        ofstream outF("users.csv",ios::trunc);
        for(auto& l:lines)outF<<l<<"\n";outF.close();
        auditLog("ADMIN","Deleted user: "+target);
        alertBanner("OK","User '"+target+"' deleted.");return true;
    }

    vector<string> getAllUsers(){
        vector<string> users;ifstream f("users.csv");if(!f.is_open())return users;
        string line,u;
        while(getline(f,line)){stringstream ss(line);getline(ss,u,',');if(!u.empty())users.push_back(u);}
        return users;
    }

    int countRows(const string& user,const string& file){
        ifstream f(file);if(!f.is_open())return 0;
        string line,u;int cnt=0;
        while(getline(f,line)){stringstream ss(line);getline(ss,u,',');if(u==user)cnt++;}
        return cnt;
    }
};

// ═══════════════════════════════════════════════════════════════════
// BASE CLASS
// ═══════════════════════════════════════════════════════════════════
class WellnessTracker {
protected:
    string username,date,time;
public:
    WellnessTracker(const string& u):username(u),date(getCurrentDate()),time(getCurrentTime()){}
    WellnessTracker(const string& u,const string& d):username(u),date(d),time(""){}
    virtual ~WellnessTracker(){}
    virtual void logData()=0;
};

// ═══════════════════════════════════════════════════════════════════
// BLOOD SUGAR TRACKER
// ═══════════════════════════════════════════════════════════════════
class BloodSugarTracker:public WellnessTracker {
private:
    int level;
    string classify(int v){
        if(v<54)  return "CRITICAL LOW";
        if(v<70)  return "LOW — HYPOGLYCEMIA";
        if(v<=130)return "IN RANGE";
        if(v<=180)return "ABOVE TARGET";
        if(v<=250)return "HIGH — HYPERGLYCEMIA";
        return "CRITICAL HIGH";
    }
    string classifyColor(int v){
        if(v<70)  return C::bRED;
        if(v<=130)return C::bGRN;
        if(v<=180)return C::bYEL;
        return C::bRED;
    }
public:
    BloodSugarTracker(const string& u,int v=0):WellnessTracker(u),level(v){}

    void logData() override {
        spinnerDelay("Saving glucose reading...");
        ofstream f("blood_sugar_logs.csv",ios::app);
        if(f.is_open()){
            f<<username<<","<<date<<","<<time<<","<<level<<"\n";f.close();
            auditLog(username,"Logged BG: "+to_string(level)+" mg/dL");
            alertBanner("OK","Blood glucose logged: "+to_string(level)+" mg/dL  ["+classify(level)+"]");
        }
    }

    void checkEmergencyAlert(){
        panelHeader("BLOOD GLUCOSE STATUS","Real-time Clinical Assessment",C::bCYN);
        boxEmpty();
        string bgLine="  CURRENT READING:      "+classifyColor(level)+C::B
                     +to_string(level)+" mg/dL"+C::R
                     +"   "+badge(classify(level),
                       (level<70||level>250)?C::bgRED:(level<=130?C::bgGRN:C::bgYEL),
                       (level<=130&&level>=70)?C::BLK:C::bWHT);
        boxRowRaw(bgLine);
        boxEmpty();

        sectionTitle("ADA REFERENCE RANGES","📊");
        vector<pair<string,int>> cols={{"RANGE",18},{"VALUES",16},{"STATUS",16}};
        tableHeader(cols);
        tableRow(cols,{"Critical Low","< 54 mg/dL","EMERGENCY"},C::bRED);
        tableRow(cols,{"Hypoglycemia","54–69 mg/dL","TREAT NOW"},C::bRED);
        tableRow(cols,{"Target Zone","70–130 mg/dL","NORMAL"},C::bGRN);
        tableRow(cols,{"Above Target","131–180 mg/dL","MONITOR"},C::bYEL);
        tableRow(cols,{"Hyperglycemia","181–250 mg/dL","CORRECT"},C::bYEL);
        tableRow(cols,{"Critical High","> 250 mg/dL","URGENT"},C::bRED);
        tableFooter(cols);
        boxEmpty(); panelFooter();

        try {
            if(level<54) throw runtime_error("CRITICAL HYPOGLYCEMIA — Call emergency services immediately.");
            if(level<70) throw runtime_error("HYPOGLYCEMIA — Take 15g fast-acting carbs. Recheck in 15 min.");
            if(level>400)throw runtime_error("SEVERE HYPERGLYCEMIA — Seek emergency care NOW.");
            if(level>250)throw runtime_error("HYPERGLYCEMIA — Check ketones. Administer correction dose.");
            if(level>180)alertBanner("WARNING","Above target range. Monitor closely.");
            else         alertBanner("OK","Blood glucose is within the target range.");
        } catch(const runtime_error& e){ alertBanner("CRITICAL",e.what()); }
    }

    void analyzeTrends(){
        spinnerDelay("Analyzing glucose history...",700);
        ifstream f("blood_sugar_logs.csv");
        if(!f.is_open()){alertBanner("INFO","No historical data available.");return;}
        string line,u,d,t,v;
        long long total=0;int count=0,high=0,low=0,crit=0,inR=0,highest=0,lowest=9999;
        string lastDate;
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,u,',');getline(ss,d,',');getline(ss,t,',');getline(ss,v,',');
            if(u==username){
                try{int val=stoi(v);total+=val;count++;
                    if(val>highest)highest=val; if(val<lowest)lowest=val;
                    lastDate=d;
                    if(val<70){low++;if(val<54)crit++;}
                    else if(val<=180)inR++;
                    else high++;
                }catch(...){}
            }
        }f.close();
        if(count==0){alertBanner("INFO","No valid readings found.");return;}

        int avg=(int)(total/count);
        double tir=(100.0*inR)/count;
        double eA1c=(avg+46.7)/28.7;

        panelHeader("GLUCOSE TREND ANALYSIS","Statistical Overview — "+username,C::bBLU);
        sectionTitle("STATISTICS","📈",C::bBLU); boxEmpty(C::bBLU);
        kvRow("Total Readings:",to_string(count),"readings",C::bYEL,C::bBLU);
        kvRow("Average Blood Glucose:",to_string(avg),"mg/dL",avg>154?C::bRED:C::bGRN,C::bBLU);
        kvRow("Highest Reading:",to_string(highest),"mg/dL",C::bRED,C::bBLU);
        kvRow("Lowest Reading:",to_string(lowest),"mg/dL",C::bYEL,C::bBLU);
        kvRow("Estimated HbA1c:",to_string(eA1c).substr(0,4),"%",eA1c>=7?C::bRED:C::bGRN,C::bBLU);
        kvRow("Last Reading Date:",lastDate,"",C::bCYN,C::bBLU);
        boxEmpty(C::bBLU);

        sectionTitle("READING DISTRIBUTION","📊",C::bBLU); boxEmpty(C::bBLU);
        auto pct=[&](int n){return to_string((int)(100.0*n/count))+"%";};
        vector<pair<string,int>> cols={{"CATEGORY",22},{"COUNT",7},{"PCT",6},{"VISUAL",22}};
        tableHeader(cols,C::bBLU);
        auto bar=[&](int n,string col){int w=(int)(20.0*n/max(1,count));return col+rep("█",w)+C::DIM+rep("░",20-w)+C::R;};
        tableRow(cols,{"In Range (70–180)",to_string(inR),pct(inR),bar(inR,C::bGRN)},C::bGRN,C::bBLU);
        tableRow(cols,{"Above Target (>180)",to_string(high),pct(high),bar(high,C::bYEL)},C::bYEL,C::bBLU);
        tableRow(cols,{"Low (<70)",to_string(low),pct(low),bar(low,C::bRED)},C::bRED,C::bBLU);
        tableRow(cols,{"Critical (<54)",to_string(crit),pct(crit),bar(crit,C::bRED)},C::bRED,C::bBLU);
        tableFooter(cols,C::bBLU); boxEmpty(C::bBLU);

        sectionTitle("TIME IN RANGE","🎯",C::bBLU); boxEmpty(C::bBLU);
        string tCol=(tir>=70)?C::bGRN:(tir>=50?C::bYEL:C::bRED);
        boxRowRaw("  "+progressBar(tir,40,tCol)+"  "+tCol+C::B+to_string((int)tir)+"%"+C::R,C::bBLU);
        boxEmpty(C::bBLU);
        if(tir>=70)boxRowRaw("  "+badgeOK("TARGET MET")+" "+C::WHT+"ADA recommends ≥70% TIR."+C::R,C::bBLU);
        else       boxRowRaw("  "+badgeHigh("BELOW TARGET")+" "+C::WHT+"Work with your care team to improve."+C::R,C::bBLU);
        boxEmpty(C::bBLU);

        sectionTitle("HbA1c INTERPRETATION","🔬",C::bBLU); boxEmpty(C::bBLU);
        string a1cLabel,a1cCol;
        if(eA1c<5.7){a1cLabel="NON-DIABETIC RANGE";a1cCol=C::bGRN;}
        else if(eA1c<6.5){a1cLabel="PRE-DIABETIC";a1cCol=C::bYEL;}
        else if(eA1c<7.0){a1cLabel="CONTROLLED DIABETES";a1cCol=C::bYEL;}
        else if(eA1c<8.0){a1cLabel="ABOVE ADA TARGET";a1cCol=C::bRED;}
        else{a1cLabel="POORLY CONTROLLED";a1cCol=C::bRED;}
        boxRowRaw("  Est. HbA1c: "+a1cCol+C::B+to_string(eA1c).substr(0,4)+"%"+C::R
                 +"   "+badge(a1cLabel,(eA1c<7.0)?C::bgGRN:C::bgRED,(eA1c<7.0)?C::BLK:C::bWHT),C::bBLU);
        boxEmpty(C::bBLU);
        boxRowRaw("  "+C::DIM+C::IT+"Estimate formula: (avg+46.7)/28.7  |  Not a clinical lab result."+C::R,C::bBLU);
        boxEmpty(C::bBLU); panelFooter(C::bBLU);
    }
};

// ═══════════════════════════════════════════════════════════════════
// INSULIN CALCULATOR
// ═══════════════════════════════════════════════════════════════════
class InsulinCalculator {
private:
    int targetBG=100,isf=50,icr=15;double duration=4.0;
public:
    void showProfiles(){
        panelHeader("INSULIN SENSITIVITY PROFILES","Select the profile matching your prescription",C::bMAG);
        boxEmpty(C::bMAG);
        vector<pair<string,int>> cols={{"PROFILE",12},{"ISF (mg/dL/u)",14},{"ICR (g/u)",10},{"TYPICAL FOR",20}};
        tableHeader(cols,C::bMAG);
        tableRow(cols,{"A  Sensitive","60","20","Lean/Type1/child"},C::bGRN,C::bMAG);
        tableRow(cols,{"B  Average","50","15","Standard adult"},C::bYEL,C::bMAG);
        tableRow(cols,{"C  Resistant","30","8","Type2/overweight"},C::bRED,C::bMAG);
        tableRow(cols,{"D  Custom","—","—","Doctor-prescribed"},C::bCYN,C::bMAG);
        tableFooter(cols,C::bMAG); boxEmpty(C::bMAG);
        sectionTitle("CLINICAL REFERENCE","📋",C::bMAG); boxEmpty(C::bMAG);
        boxRowRaw("  "+C::bWHT+"ISF"+C::R+C::WHT+": How much 1 unit lowers BG (mg/dL per unit)."+C::R,C::bMAG);
        boxRowRaw("  "+C::bWHT+"ICR"+C::R+C::WHT+": Grams of carbs covered by 1 unit."+C::R,C::bMAG);
        boxRowRaw("  "+C::bWHT+"IOB"+C::R+C::WHT+": Active insulin — prevents dangerous stacking."+C::R,C::bMAG);
        boxRowRaw("  "+C::bWHT+"Target"+C::R+C::WHT+": 80–130 mg/dL (ADA 2024 guideline)."+C::R,C::bMAG);
        boxEmpty(C::bMAG); panelFooter(C::bMAG);
    }

    void setProfile(char c){
        switch(tolower(c)){
            case 'a':isf=60;icr=20;break;
            case 'b':isf=50;icr=15;break;
            case 'c':isf=30;icr=8;break;
            case 'd':
                prompt("Your ISF (e.g. 50)");cin>>isf;
                prompt("Your ICR (e.g. 15)");cin>>icr;break;
        }
    }

    void calculateDose(int bg,int carbs,double lastDose=0,double hoursAgo=0){
        spinnerDelay("Computing insulin dose...");
        double iob=0;
        if(lastDose>0&&hoursAgo<duration)iob=max(0.0,lastDose*(1.0-(hoursAgo/duration)));
        double correction=0;
        if(bg>targetBG)correction=max(0.0,((double)(bg-targetBG)/isf)-iob);
        double meal=(double)carbs/icr;
        double total=correction+meal;
        double rounded=round(total*2.0)/2.0;
        string bgCol=(bg<70)?C::bRED:(bg<=130?C::bGRN:C::bYEL);

        panelHeader("INSULIN DOSE CALCULATION","Clinical Decision Support",C::bMAG);
        sectionTitle("PATIENT STATE","🩺",C::bMAG); boxEmpty(C::bMAG);
        kvRow("Current Blood Glucose:",to_string(bg),"mg/dL",bgCol,C::bMAG);
        kvRow("Target Blood Glucose:",to_string(targetBG),"mg/dL",C::bGRN,C::bMAG);
        kvRow("Carbohydrates to Cover:",to_string(carbs),"grams",C::bYEL,C::bMAG);
        kvRow("ISF (Correction Factor):",to_string(isf),"mg/dL per unit",C::bCYN,C::bMAG);
        kvRow("ICR (Carb Ratio):",to_string(icr),"grams per unit",C::bCYN,C::bMAG);
        boxEmpty(C::bMAG);
        if(iob>0.01){
            sectionTitle("INSULIN ON BOARD","⏱",C::bMAG); boxEmpty(C::bMAG);
            boxRowRaw("  "+badgeHigh("IOB ACTIVE")+" "+C::WHT+to_string(iob).substr(0,4)+" units still active."+C::R,C::bMAG);
            boxRowRaw("  "+C::DIM+"Correction reduced to prevent hypoglycemia."+C::R,C::bMAG);
            boxEmpty(C::bMAG);
        }
        sectionTitle("DOSE BREAKDOWN","💊",C::bMAG); boxEmpty(C::bMAG);
        kvRow("Correction Dose:",to_string(correction).substr(0,5),"units",C::bYEL,C::bMAG);
        kvRow("Meal Coverage Dose:",to_string(meal).substr(0,5),"units",C::bYEL,C::bMAG);
        boxEmpty(C::bMAG);

        sectionTitle("RECOMMENDED DOSE","➤",C::bMAG); boxEmpty(C::bMAG);
        string dLine="  ADMINISTER:   "+C::bGRN+C::B+to_string(rounded)+" units"+C::R
                    +"   "+C::DIM+"(rounded to nearest 0.5u for pen/pump)"+C::R;
        boxRowRaw(dLine,C::bMAG); boxEmpty(C::bMAG);

        sectionTitle("SAFETY FLAGS","🛡",C::bMAG); boxEmpty(C::bMAG);
        if(bg<70)
            boxRowRaw("  "+badgeCrit("DO NOT INJECT")+" "+C::WHT+"BG is LOW. Treat hypoglycemia first."+C::R,C::bMAG);
        else if(rounded==0)
            boxRowRaw("  "+badgeOK("NO DOSE NEEDED")+" "+C::WHT+"BG at or below target."+C::R,C::bMAG);
        else if(rounded>20)
            boxRowRaw("  "+badgeHigh("VERIFY WITH DOCTOR")+" "+C::WHT+"Dose >20u — confirm with provider."+C::R,C::bMAG);
        else
            boxRowRaw("  "+badgeOK("SAFE TO ADMINISTER")+" "+C::WHT+"Dose within normal clinical limits."+C::R,C::bMAG);
        boxEmpty(C::bMAG);
        boxRowRaw("  "+C::DIM+C::IT+"Always verify doses with your endocrinologist before injecting."+C::R,C::bMAG);
        boxEmpty(C::bMAG); panelFooter(C::bMAG);
    }
};

// ═══════════════════════════════════════════════════════════════════
// DIET TRACKER
// ═══════════════════════════════════════════════════════════════════
class DietTracker:public WellnessTracker {
private:
    string meal;int carbs;
public:
    DietTracker(const string& u,const string& m,int c):WellnessTracker(u),meal(m),carbs(c){}
    DietTracker(const string& u,const string& d,bool):WellnessTracker(u,d),meal(""),carbs(0){}

    void logData() override {
        spinnerDelay("Saving meal entry...");
        ofstream f("diet_logs.csv",ios::app);
        if(f.is_open()){
            f<<username<<","<<date<<","<<time<<","<<meal<<","<<carbs<<"\n";f.close();
            auditLog(username,"Meal: "+meal+" ("+to_string(carbs)+"g)");
            alertBanner("OK","Meal logged: "+meal+" — "+to_string(carbs)+"g carbs");
        }
    }

    void calculateDailyCarbs(){
        spinnerDelay("Fetching nutrition data...");
        ifstream f("diet_logs.csv");
        if(!f.is_open()){alertBanner("INFO","No diet data found.");return;}
        string line,u,d,t,m,c;int total=0;
        vector<tuple<string,string,int>> meals;
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,u,',');getline(ss,d,',');getline(ss,t,',');
            getline(ss,m,',');getline(ss,c,',');
            if(u==username&&d==date){try{int cv=stoi(c);total+=cv;meals.emplace_back(t,m,cv);}catch(...){}}}
        f.close();

        panelHeader("DAILY NUTRITION LOG","Date: "+date+" — "+username,C::bGRN);
        boxEmpty(C::bGRN);
        vector<pair<string,int>> cols={{"TIME",10},{"MEAL ITEM",30},{"CARBS (g)",9}};
        tableHeader(cols,C::bGRN);
        if(meals.empty())tableRow(cols,{"—","No meals logged for this date","—"},C::DIM,C::bGRN);
        for(auto& [mt,mn,mc]:meals)
            tableRow(cols,{mt,mn,to_string(mc)},(mc>60?C::bYEL:C::WHT),C::bGRN);
        tableFooter(cols,C::bGRN); boxEmpty(C::bGRN);

        sectionTitle("DAILY TOTALS","🥗",C::bGRN); boxEmpty(C::bGRN);
        kvRow("Meals Logged:",to_string(meals.size()),"entries",C::bCYN,C::bGRN);
        kvRow("Total Carbohydrates:",to_string(total),"grams",
              total>200?C::bRED:total>130?C::bYEL:C::bGRN,C::bGRN);
        boxEmpty(C::bGRN);
        if(total>200)      boxRowRaw("  "+badgeHigh("HIGH INTAKE")+" "+C::WHT+"Consider reducing carbs in next meal."+C::R,C::bGRN);
        else if(total<50)  boxRowRaw("  "+badgeInfo("LOW INTAKE")+" "+C::WHT+"Ensure adequate nutritional intake."+C::R,C::bGRN);
        else               boxRowRaw("  "+badgeOK("BALANCED")+" "+C::WHT+"Carb intake is within a healthy range."+C::R,C::bGRN);
        boxEmpty(C::bGRN); panelFooter(C::bGRN);
    }
};

// ═══════════════════════════════════════════════════════════════════
// FAMILY HISTORY
// ═══════════════════════════════════════════════════════════════════
class FamilyHistory {
private:
    string username,relation,condition;
public:
    FamilyHistory(const string& u,const string& r="",const string& c=""):username(u),relation(r),condition(c){}

    void saveHistory(){
        ofstream f("family_history.csv",ios::app);
        if(f.is_open()){f<<username<<","<<relation<<","<<condition<<"\n";f.close();
            auditLog(username,"Family history: "+relation); alertBanner("OK","Family history entry saved.");}
    }

    void viewHistory(){
        spinnerDelay("Loading family records...");
        ifstream f("family_history.csv");
        if(!f.is_open()){alertBanner("INFO","No family history on record.");return;}
        panelHeader("FAMILY MEDICAL HISTORY","Hereditary Risk Assessment — "+username,C::bYEL);
        boxEmpty(C::bYEL);
        vector<pair<string,int>> cols={{"RELATION",18},{"MEDICAL CONDITION",42}};
        tableHeader(cols,C::bYEL);
        string line,u,r,c;bool found=false;
        while(getline(f,line)){
            stringstream ss(line);getline(ss,u,',');getline(ss,r,',');getline(ss,c,',');
            if(u==username){tableRow(cols,{r,c},C::WHT,C::bYEL);found=true;}
        }f.close();
        if(!found)tableRow(cols,{"—","No entries found"},C::DIM,C::bYEL);
        tableFooter(cols,C::bYEL); boxEmpty(C::bYEL); panelFooter(C::bYEL);
    }
};

// ═══════════════════════════════════════════════════════════════════
// AI CHATBOT — DiaBot v3
// ═══════════════════════════════════════════════════════════════════
class AIChatbot {
private:
    struct Rule{vector<string> kw;string cat,icon,resp;};
    vector<Rule> rules;

    void build(){
        rules={
          {{"diet","food","eat","meal","carb","gi","nutrition"},"DIETARY GUIDANCE","🥗",
           "RECOMMENDED FOODS FOR DIABETES:\n"
           "  Low-GI choices:  Whole wheat roti, oats, brown rice, barley.\n"
           "  Legumes:         Lentils (dal), chickpeas, rajma, moong.\n"
           "  Vegetables:      Leafy greens, broccoli, cauliflower, spinach.\n"
           "  Proteins:        Eggs, fish, paneer, tofu, skinless chicken.\n"
           "  Fats:            Olive oil, nuts (almonds), avocado.\n"
           "  AVOID:           Maida, white rice, sugary drinks, fried snacks.\n"
           "  PLATE METHOD:    1/2 non-starchy veg | 1/4 protein | 1/4 carbs."},
          {{"hypo","low sugar","low blood","dizzy","shaking","sweating","70"},"HYPOGLYCEMIA PROTOCOL","🚨",
           "15-15 RULE — FOLLOW IMMEDIATELY:\n"
           "  Step 1:  Take 15g fast-acting carbs (any one of):\n"
           "           • 4 glucose tablets\n"
           "           • 150 mL fruit juice\n"
           "           • 3 tsp sugar in water\n"
           "           • 1 tbsp honey\n"
           "  Step 2:  Wait 15 minutes. Do NOT eat more yet.\n"
           "  Step 3:  Recheck blood glucose.\n"
           "  Step 4:  Still <70? Repeat step 1.\n"
           "  Step 5:  Once >70, eat a protein snack.\n"
           "  EMERGENCY: Unconscious → call 112 immediately."},
          {{"high sugar","hyperglycemia","ketone","250","300","thirst","urinate"},"HYPERGLYCEMIA MANAGEMENT","⚠",
           "STEPS FOR HIGH BLOOD SUGAR:\n"
           "  1. Check for ketones if BG > 250 mg/dL.\n"
           "  2. Drink 2-3 glasses of water to aid glucose clearance.\n"
           "  3. Use the Insulin Calculator (Option 1) for correction.\n"
           "  4. Avoid all carbohydrates until BG normalizes.\n"
           "  5. Light 10-min walk may help lower BG.\n"
           "  URGENT: BG >400 or ketones positive → emergency care.\n"
           "  Causes:  Missed dose, stress, illness, high-carb meal."},
          {{"insulin","dose","units","injection","pen","pump","iob"},"INSULIN EDUCATION","💉",
           "INSULIN TYPES:\n"
           "  Rapid-Acting (Aspart/Lispro): Onset 15min, peak 1-2h, lasts 4h.\n"
           "  Short-Acting (Regular):        Onset 30min, peak 2-3h, lasts 6h.\n"
           "  Long-Acting  (Glargine):       Lasts 20-24h, flat profile.\n"
           "  DOSE FORMULA:\n"
           "    Correction = (Current BG − Target) ÷ ISF\n"
           "    Meal dose  = Carbs ÷ ICR\n"
           "    Total      = Correction + Meal − IOB\n"
           "  Use Option 1 in the dashboard for safe calculation."},
          {{"exercise","workout","walk","run","gym","yoga","sport"},"EXERCISE GUIDANCE","🏃",
           "EXERCISE & GLUCOSE MANAGEMENT:\n"
           "  BEFORE: Check BG. If <100, eat 15g carbs first.\n"
           "  DURING: Keep glucose tabs or juice on hand.\n"
           "  AFTER:  Recheck at 2h and 4h — delayed lows are common.\n"
           "  Aerobic (walk/cycle): Generally LOWERS BG within 30 min.\n"
           "  Strength training:    May temporarily RAISE BG.\n"
           "  TARGET:  150 min/week moderate activity (ADA 2024).\n"
           "  TIP:     Evening exercise may cause overnight hypoglycemia."},
          {{"sleep","tired","fatigue","insomnia","rest"},"SLEEP & GLUCOSE","😴",
           "SLEEP AFFECTS BLOOD SUGAR:\n"
           "  Poor sleep raises cortisol → increases insulin resistance.\n"
           "  Target:    7-9 hours of quality sleep per night.\n"
           "  Bedtime BG target: 100-140 mg/dL.\n"
           "  If BG <100 at bedtime: eat a small protein snack.\n"
           "  If BG >180 at bedtime: consider correction (consult doctor).\n"
           "  Avoid screens, caffeine, and heavy meals 2h before sleep."},
          {{"stress","anxiety","mental","worry","cortisol"},"STRESS MANAGEMENT","🧘",
           "STRESS & BLOOD SUGAR:\n"
           "  Stress hormones (cortisol, adrenaline) raise blood glucose.\n"
           "  Techniques: 4-7-8 breathing, meditation, gentle yoga.\n"
           "  Track:    Log your BG when stressed to identify patterns.\n"
           "  Illness (fever, infection) is also a major stress trigger.\n"
           "  Seek:     Mental health support if stress is persistent."},
          {{"water","hydration","drink","thirst","dehydrat"},"HYDRATION PROTOCOL","💧",
           "HYDRATION & DIABETES:\n"
           "  High BG → excess urination → dehydration risk.\n"
           "  Target:  8-10 glasses (2-2.5L) of water daily.\n"
           "  Best:    Plain water, herbal/green tea, infused water.\n"
           "  Avoid:   Sodas, fruit juices, energy drinks.\n"
           "  Warning: Dehydration can falsely elevate glucose readings.\n"
           "  Signs:   Dark urine, dry mouth, headache, dizziness."},
          {{"a1c","hba1c","hemoglobin","3 month","three month"},"HbA1c GUIDE","🔬",
           "UNDERSTANDING HbA1c:\n"
           "  Reflects your average glucose over the past 2-3 months.\n"
           "  ADA 2024 Target: <7.0% for most adults with diabetes.\n"
           "  HbA1c Reference Table:\n"
           "    5.0% = 97 mg/dL     6.0% = 126 mg/dL\n"
           "    7.0% = 154 mg/dL    8.0% = 183 mg/dL\n"
           "    9.0% = 212 mg/dL   10.0% = 240 mg/dL\n"
           "  Get tested every 3 months if not at goal, 6 months if stable."},
          {{"foot","neuropathy","tingling","numb","wound","blister"},"FOOT CARE","🦶",
           "DIABETIC FOOT CARE PROTOCOL:\n"
           "  DAILY: Inspect feet for cuts, blisters, redness, swelling.\n"
           "  WASH:  Warm water (not hot). Dry thoroughly, especially toes.\n"
           "  MOISTURE: Apply lotion — avoid between toes (fungal risk).\n"
           "  FOOTWEAR: Wear diabetic footwear. No bare feet outdoors.\n"
           "  REPORT: Any wound not healed in 2-3 days to your doctor.\n"
           "  ALERT: Tingling or numbness may indicate neuropathy."},
        };
    }
    bool hasKw(const string& inp,const vector<string>& kws){
        for(auto& k:kws)if(inp.find(k)!=string::npos)return true;return false;
    }
public:
    AIChatbot(){build();}

    void session(const string& user){
        panelHeader("DIABOT CLINICAL ASSISTANT v3",
                    "AI-Powered Diabetes Guidance  |  Type 'exit' to leave",C::bMAG);
        boxEmpty(C::bMAG);
        boxRowRaw("  "+C::bWHT+"Topics: "+C::R,C::bMAG);
        boxRowRaw("  "+C::DIM+C::WHT+"diet  •  low sugar  •  high sugar  •  insulin  •  exercise"+C::R,C::bMAG);
        boxRowRaw("  "+C::DIM+C::WHT+"sleep  •  stress  •  hydration  •  HbA1c  •  foot care"+C::R,C::bMAG);
        boxEmpty(C::bMAG); panelFooter(C::bMAG);

        while(true){
            prompt("You",true);
            string q;getline(cin,q);
            if(q.empty())continue;
            string lower=q;
            transform(lower.begin(),lower.end(),lower.begin(),::tolower);
            if(lower=="exit"||lower=="quit"||lower=="bye"){
                alertBanner("OK","DiaBot session ended. Stay healthy!");
                auditLog(user,"DiaBot session ended.");break;
            }
            auditLog(user,"DiaBot: "+q.substr(0,40));
            spinnerDelay("DiaBot thinking...",400);
            bool found=false;
            for(auto& rule:rules){
                if(hasKw(lower,rule.kw)){
                    panelHeader("DIABOT: "+rule.cat,rule.icon+"  Clinical Guidance",C::bMAG);
                    boxEmpty(C::bMAG);
                    stringstream ss(rule.resp);string line;
                    while(getline(ss,line)){
                        if(line.empty()){boxEmpty(C::bMAG);continue;}
                        if(line[0]!=' ')
                            boxRowRaw("  "+C::bYEL+C::B+line+C::R,C::bMAG);
                        else
                            boxRowRaw("  "+C::WHT+line+C::R,C::bMAG);
                    }
                    boxEmpty(C::bMAG);
                    boxRowRaw("  "+C::DIM+C::IT+"⚕  Always consult your endocrinologist for personalized advice."+C::R,C::bMAG);
                    boxEmpty(C::bMAG); panelFooter(C::bMAG);
                    found=true;break;
                }
            }
            if(!found){
                panelHeader("DIABOT","I need more context — try one of these topics:",C::bMAG);
                boxEmpty(C::bMAG);
                boxRowRaw("  "+C::WHT+"diet, low sugar, high sugar, insulin, exercise,"+C::R,C::bMAG);
                boxRowRaw("  "+C::WHT+"sleep, stress, hydration, HbA1c, or foot care."+C::R,C::bMAG);
                boxEmpty(C::bMAG); panelFooter(C::bMAG);
            }
        }
    }
};

// ═══════════════════════════════════════════════════════════════════
// SYMPTOM TRACKER
// ═══════════════════════════════════════════════════════════════════
class SymptomTracker:public WellnessTracker {
private:
    string desc;
public:
    SymptomTracker(const string& u,const string& d=""):WellnessTracker(u),desc(d){}

    void logData() override {
        spinnerDelay("Saving symptom...");
        ofstream f("symptom_logs.csv",ios::app);
        if(f.is_open()){f<<username<<","<<date<<","<<time<<","<<desc<<"\n";f.close();
            auditLog(username,"Symptom: "+desc.substr(0,30));alertBanner("OK","Symptom logged.");}
    }

    void viewSymptoms(){
        spinnerDelay("Loading symptom history...");
        ifstream f("symptom_logs.csv");
        if(!f.is_open()){alertBanner("INFO","No symptoms on record.");return;}
        panelHeader("SYMPTOM HISTORY","Clinical Log — "+username,C::bYEL);
        boxEmpty(C::bYEL);
        vector<pair<string,int>> cols={{"DATE",12},{"TIME",10},{"SYMPTOM",38}};
        tableHeader(cols,C::bYEL);
        string line,u,d,t,s;int cnt=0;
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,u,',');getline(ss,d,',');getline(ss,t,',');getline(ss,s,',');
            if(u==username){tableRow(cols,{d,t,s},C::WHT,C::bYEL);cnt++;}
        }f.close();
        if(cnt==0)tableRow(cols,{"—","—","No symptoms logged"},C::DIM,C::bYEL);
        tableFooter(cols,C::bYEL); boxEmpty(C::bYEL);
        kvRow("Total Entries:",to_string(cnt),"symptoms",C::bYEL,C::bYEL);
        boxEmpty(C::bYEL); panelFooter(C::bYEL);
    }
};

// ═══════════════════════════════════════════════════════════════════
// SLEEP & HYDRATION TRACKER
// ═══════════════════════════════════════════════════════════════════
class SleepHydrationTracker:public WellnessTracker {
private:
    int sleepH,waterG;
public:
    SleepHydrationTracker(const string& u,int s=0,int w=0):WellnessTracker(u),sleepH(s),waterG(w){}

    void logData() override {
        spinnerDelay("Saving wellness data...");
        ofstream f("sleep_hydration_logs.csv",ios::app);
        if(f.is_open()){f<<username<<","<<date<<","<<time<<","<<sleepH<<","<<waterG<<"\n";f.close();
            auditLog(username,"Sleep:"+to_string(sleepH)+"h Water:"+to_string(waterG)+"gl");
            alertBanner("OK","Sleep & hydration data logged.");}
    }

    void analyze(){
        spinnerDelay("Analyzing wellness data...",600);
        ifstream f("sleep_hydration_logs.csv");
        if(!f.is_open()){alertBanner("INFO","No data found.");return;}
        string line,u,d,t,s,w;
        int ts=0,tw=0,cnt=0,minS=99,maxS=0,minW=99,maxW=0;
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,u,',');getline(ss,d,',');getline(ss,t,',');
            getline(ss,s,',');getline(ss,w,',');
            if(u==username){try{int sv=stoi(s),wv=stoi(w);ts+=sv;tw+=wv;cnt++;
                if(sv<minS)minS=sv;if(sv>maxS)maxS=sv;
                if(wv<minW)minW=wv;if(wv>maxW)maxW=wv;}catch(...){}
            }
        }f.close();
        if(cnt==0){alertBanner("INFO","No valid entries.");return;}
        int avgS=ts/cnt,avgW=tw/cnt;

        panelHeader("SLEEP & HYDRATION ANALYSIS","Wellness Summary — "+username,C::bBLU);
        sectionTitle("SLEEP METRICS","😴",C::bBLU); boxEmpty(C::bBLU);
        kvRow("Average Sleep:",to_string(avgS),"hrs/night",avgS>=7?C::bGRN:C::bRED,C::bBLU);
        kvRow("Best Night:",to_string(maxS),"hours",C::bGRN,C::bBLU);
        kvRow("Worst Night:",to_string(minS),"hours",C::bRED,C::bBLU);
        double spc=min(100.0,(double)avgS/9.0*100.0);
        string sCol=avgS>=7?C::bGRN:C::bRED;
        boxRowRaw("  Sleep Quality:   "+progressBar(spc,38,sCol)+"  "+sCol+C::B+to_string(avgS)+"h"+C::R,C::bBLU);
        boxEmpty(C::bBLU);
        if(avgS<7)      boxRowRaw("  "+badgeCrit("INSUFFICIENT")+" "+C::WHT+"<7h raises cortisol → insulin resistance."+C::R,C::bBLU);
        else if(avgS<8) boxRowRaw("  "+badgeOK("ADEQUATE")+" "+C::WHT+"Meeting minimum recommendation."+C::R,C::bBLU);
        else            boxRowRaw("  "+badgeOK("EXCELLENT")+" "+C::WHT+"Optimal recovery and glucose regulation."+C::R,C::bBLU);
        boxEmpty(C::bBLU);

        sectionTitle("HYDRATION METRICS","💧",C::bBLU); boxEmpty(C::bBLU);
        kvRow("Average Daily Intake:",to_string(avgW),"glasses/day",avgW>=8?C::bGRN:C::bYEL,C::bBLU);
        kvRow("Best Day:",to_string(maxW),"glasses",C::bGRN,C::bBLU);
        kvRow("Worst Day:",to_string(minW),"glasses",C::bRED,C::bBLU);
        double wpc=min(100.0,(double)avgW/10.0*100.0);
        string wCol=avgW>=8?C::bGRN:C::bYEL;
        boxRowRaw("  Hydration Level: "+progressBar(wpc,38,wCol)+"  "+wCol+C::B+to_string(avgW)+"gl"+C::R,C::bBLU);
        boxEmpty(C::bBLU);
        if(avgW<6)      boxRowRaw("  "+badgeCrit("DEHYDRATED")+" "+C::WHT+"Risk of falsely elevated glucose."+C::R,C::bBLU);
        else if(avgW<8) boxRowRaw("  "+badgeHigh("LOW HYDRATION")+" "+C::WHT+"Aim for 8-10 glasses daily."+C::R,C::bBLU);
        else            boxRowRaw("  "+badgeOK("WELL HYDRATED")+" "+C::WHT+"Excellent hydration levels."+C::R,C::bBLU);
        boxEmpty(C::bBLU);
        kvRow("Days Analyzed:",to_string(cnt),"entries",C::bCYN,C::bBLU);
        boxEmpty(C::bBLU); panelFooter(C::bBLU);
    }
};

// ═══════════════════════════════════════════════════════════════════
// HEALTH SUMMARY REPORT
// ═══════════════════════════════════════════════════════════════════
void printHealthSummary(const string& user){
    spinnerDelay("Generating patient report...",900);
    panelHeader("PATIENT HEALTH SUMMARY","DiaWell Clinical Platform  |  "+user+"  |  "+getTimestamp(),C::bCYN);
    boxEmpty();

    // Blood Sugar
    {ifstream f("blood_sugar_logs.csv");
    long long total=0;int count=0,high=0,low=0,inR=0,highest=0,lowest=9999;
    string line,u,d,t,v,lastV="N/A",lastD="—";
    while(getline(f,line)){stringstream ss(line);getline(ss,u,',');getline(ss,d,',');
        getline(ss,t,',');getline(ss,v,',');
        if(u==user){try{int val=stoi(v);total+=val;count++;
            if(val>highest)highest=val;if(val<lowest)lowest=val;
            if(val>=70&&val<=180)inR++;else if(val>180)high++;else low++;
            lastV=v;lastD=d;}catch(...){}}
    }
    sectionTitle("BLOOD GLUCOSE","🩸"); boxEmpty();
    if(count>0){
        int avg=(int)(total/count);double tir=100.0*inR/count;double eA1c=(avg+46.7)/28.7;
        kvRow("Readings Logged:",to_string(count),"readings");
        kvRow("Average BG:",to_string(avg),"mg/dL",avg>154?C::bRED:C::bGRN);
        kvRow("Estimated HbA1c:",to_string(eA1c).substr(0,4),"%",eA1c>=7?C::bRED:C::bGRN);
        kvRow("Time in Range:",to_string((int)tir)+"%","(70-180 mg/dL)",tir>=70?C::bGRN:C::bYEL);
        kvRow("Highest:",to_string(highest),"mg/dL",C::bRED);
        kvRow("Lowest:",to_string(lowest),"mg/dL",C::bYEL);
        kvRow("High Episodes (>180):",to_string(high));
        kvRow("Low Episodes (<70):",to_string(low),"",low>0?C::bRED:C::bGRN);
        kvRow("Last Reading:",lastV+" mg/dL  on  "+lastD);
    }else boxRowRaw("  "+C::DIM+"No blood glucose data on record."+C::R);
    boxEmpty();}

    // Diet
    {ifstream f("diet_logs.csv");
    string line,u,d,t,m,c,today=getCurrentDate();int totalC=0,meals=0;
    while(getline(f,line)){stringstream ss(line);getline(ss,u,',');getline(ss,d,',');
        getline(ss,t,',');getline(ss,m,',');getline(ss,c,',');
        if(u==user&&d==today){try{totalC+=stoi(c);meals++;}catch(...){}}}
    sectionTitle("NUTRITION — TODAY","🥗"); boxEmpty();
    kvRow("Meals Logged Today:",to_string(meals),"entries");
    kvRow("Total Carbs Today:",to_string(totalC),"grams",totalC>200?C::bRED:totalC>130?C::bYEL:C::bGRN);
    boxEmpty();}

    // Sleep & Hydration
    {ifstream f("sleep_hydration_logs.csv");
    string line,u,d,t,s,w;int ts=0,tw=0,cnt=0;
    while(getline(f,line)){stringstream ss(line);getline(ss,u,',');getline(ss,d,',');
        getline(ss,t,',');getline(ss,s,',');getline(ss,w,',');
        if(u==user){try{ts+=stoi(s);tw+=stoi(w);cnt++;}catch(...){}}}
    sectionTitle("SLEEP & HYDRATION","💤"); boxEmpty();
    if(cnt>0){kvRow("Avg Sleep:",to_string(ts/cnt),"hrs/night",ts/cnt>=7?C::bGRN:C::bRED);
              kvRow("Avg Hydration:",to_string(tw/cnt),"glasses/day",tw/cnt>=8?C::bGRN:C::bYEL);}
    else boxRowRaw("  "+C::DIM+"No sleep/hydration data logged."+C::R);
    boxEmpty();}

    // Symptoms
    {ifstream f("symptom_logs.csv");
    string line,u,d,t,s,lastS="—",lastD="—";int cnt=0;
    while(getline(f,line)){stringstream ss(line);getline(ss,u,',');getline(ss,d,',');
        getline(ss,t,',');getline(ss,s,',');if(u==user){cnt++;lastS=s;lastD=d;}}
    sectionTitle("SYMPTOMS","🤒"); boxEmpty();
    kvRow("Total Logged:",to_string(cnt),"symptoms");
    if(cnt>0)kvRow("Most Recent:",lastS.substr(0,30)+" on "+lastD);
    boxEmpty();}

    sectionTitle("CLINICAL NOTES","📋"); boxEmpty();
    boxRowRaw("  "+C::DIM+C::IT+"This report is generated from your logged data only."+C::R);
    boxRowRaw("  "+C::DIM+C::IT+"Consult your endocrinologist for clinical decisions."+C::R);
    boxRowRaw("  "+C::DIM+C::IT+"Schedule laboratory HbA1c test every 3-6 months."+C::R);
    boxEmpty(); panelFooter();
    auditLog(user,"Viewed health summary.");
}

// ═══════════════════════════════════════════════════════════════════
// ADMIN PANEL — View registered users and their details
// ═══════════════════════════════════════════════════════════════════
void runAdminPanel(UserManager& auth){

    while(true){
        auto users = auth.getAllUsers();

        panelHeader("ADMIN PANEL", "DiaWell  |  Logged in as: admin  |  "+getTimestamp(), C::bRED);
        boxEmpty(C::bRED);
        menuItem("1", "View All Registered Users", "List every user registered on the portal");
        menuItem("2", "View a User's Details",     "See full health data for a specific user");
        menuItem("0", "Logout",                    "Exit admin panel");
        boxEmpty(C::bRED);
        panelFooter(C::bRED);

        prompt("Choice", true);
        int ch; cin >> ch;
        if(cin.fail()){ cin.clear(); cin.ignore(10000,'\n'); alertBanner("WARNING","Please enter a number."); continue; }

        // ── Option 1: List all registered users ───────────────────
        if(ch == 1){
            panelHeader("REGISTERED USERS", to_string(users.size())+" user(s) found", C::bRED);
            boxEmpty(C::bRED);

            if(users.empty()){
                boxRow("  No users have registered yet.", C::bRED, C::DIM+C::WHT);
            } else {
                // Table: #  |  Username  |  BG Logs  |  Diet Logs  |  Symptoms  |  Sleep
                vector<pair<string,int>> cols = {{"#",4},{"USERNAME",20},{"BG LOGS",9},{"DIET LOGS",10},{"SYMPTOMS",10},{"SLEEP",7}};
                tableHeader(cols, C::bRED);
                int i = 1;
                for(auto& u : users){
                    int bg   = auth.countRows(u, "blood_sugar_logs.csv");
                    int diet = auth.countRows(u, "diet_logs.csv");
                    int sym  = auth.countRows(u, "symptom_logs.csv");
                    int slp  = auth.countRows(u, "sleep_hydration_logs.csv");
                    tableRow(cols,
                        { to_string(i++), u,
                          to_string(bg), to_string(diet),
                          to_string(sym), to_string(slp) },
                        C::WHT, C::bRED);
                }
                tableFooter(cols, C::bRED);
            }

            boxEmpty(C::bRED);
            panelFooter(C::bRED);

        // ── Option 2: View one user's details ─────────────────────
        } else if(ch == 2){
            // First show the user list so admin knows who exists
            if(users.empty()){
                alertBanner("INFO","No users registered yet.");
                continue;
            }

            cout << "\n" << C::bWHT << "  Registered users: ";
            for(size_t i=0;i<users.size();i++){
                cout << C::bCYN << users[i] << C::R;
                if(i+1<users.size()) cout << ", ";
            }
            cout << "\n";

            prompt("Enter username to view", true);
            string target; cin >> target;

            // Check the user exists
            bool found = false;
            for(auto& u : users) if(u == target){ found = true; break; }
            if(!found){ alertBanner("WARNING","User '"+target+"' not found."); continue; }

            // ── User detail panel ──────────────────────────────────
            panelHeader("USER DETAILS", "Patient: "+target, C::bRED);
            boxEmpty(C::bRED);

            // --- Blood sugar summary ---
            sectionTitle("BLOOD GLUCOSE", "🩸", C::bRED);
            boxEmpty(C::bRED);
            {
                ifstream f("blood_sugar_logs.csv");
                string line, u, d, t, v;
                int count=0, high=0, low=0; long long total=0;
                int highest=0, lowest=9999;
                string lastVal="—", lastDate="—";
                while(getline(f,line)){
                    stringstream ss(line);
                    getline(ss,u,','); getline(ss,d,',');
                    getline(ss,t,','); getline(ss,v,',');
                    if(u==target){
                        try{
                            int val=stoi(v); total+=val; count++;
                            if(val>highest) highest=val;
                            if(val<lowest)  lowest=val;
                            if(val>180) high++;
                            if(val<70)  low++;
                            lastVal=v; lastDate=d;
                        }catch(...){}
                    }
                }
                if(count==0){
                    boxRow("  No blood glucose readings logged yet.", C::bRED, C::DIM+C::WHT);
                } else {
                    int avg=(int)(total/count);
                    kvRow("  Total Readings:",    to_string(count),   "readings", C::bYEL, C::bRED);
                    kvRow("  Average BG:",        to_string(avg),     "mg/dL",    avg>154?C::bRED:C::bGRN, C::bRED);
                    kvRow("  Highest Reading:",   to_string(highest), "mg/dL",    C::bRED, C::bRED);
                    kvRow("  Lowest Reading:",    to_string(lowest),  "mg/dL",    C::bYEL, C::bRED);
                    kvRow("  High Episodes >180:",to_string(high),    "",         high>0?C::bRED:C::bGRN, C::bRED);
                    kvRow("  Low Episodes <70:",  to_string(low),     "",         low>0?C::bRED:C::bGRN,  C::bRED);
                    kvRow("  Last Reading:",      lastVal+" mg/dL on "+lastDate, "", C::bCYN, C::bRED);
                }
            }
            boxEmpty(C::bRED);

            // --- Diet summary ---
            sectionTitle("DIET LOGS", "🥗", C::bRED);
            boxEmpty(C::bRED);
            {
                ifstream f("diet_logs.csv");
                string line, u, d, t, m, c;
                int meals=0, totalCarbs=0;
                while(getline(f,line)){
                    stringstream ss(line);
                    getline(ss,u,','); getline(ss,d,',');
                    getline(ss,t,','); getline(ss,m,','); getline(ss,c,',');
                    if(u==target){ try{ totalCarbs+=stoi(c); meals++; }catch(...){} }
                }
                if(meals==0){
                    boxRow("  No meals logged yet.", C::bRED, C::DIM+C::WHT);
                } else {
                    kvRow("  Total Meals Logged:", to_string(meals),      "entries", C::bYEL, C::bRED);
                    kvRow("  Total Carbs Logged:", to_string(totalCarbs), "grams",   C::bYEL, C::bRED);
                }
            }
            boxEmpty(C::bRED);

            // --- Symptom summary ---
            sectionTitle("SYMPTOMS", "🤒", C::bRED);
            boxEmpty(C::bRED);
            {
                ifstream f("symptom_logs.csv");
                string line, u, d, t, s;
                int cnt=0; string lastSym="—", lastDate="—";
                while(getline(f,line)){
                    stringstream ss(line);
                    getline(ss,u,','); getline(ss,d,',');
                    getline(ss,t,','); getline(ss,s,',');
                    if(u==target){ cnt++; lastSym=s; lastDate=d; }
                }
                if(cnt==0){
                    boxRow("  No symptoms logged yet.", C::bRED, C::DIM+C::WHT);
                } else {
                    kvRow("  Total Symptoms:", to_string(cnt), "entries", C::bYEL, C::bRED);
                    kvRow("  Last Symptom:",   lastSym+" on "+lastDate, "", C::bCYN, C::bRED);
                }
            }
            boxEmpty(C::bRED);

            // --- Sleep & Hydration summary ---
            sectionTitle("SLEEP & HYDRATION", "💤", C::bRED);
            boxEmpty(C::bRED);
            {
                ifstream f("sleep_hydration_logs.csv");
                string line, u, d, t, s, w;
                int ts=0, tw=0, cnt=0;
                while(getline(f,line)){
                    stringstream ss(line);
                    getline(ss,u,','); getline(ss,d,',');
                    getline(ss,t,','); getline(ss,s,','); getline(ss,w,',');
                    if(u==target){ try{ ts+=stoi(s); tw+=stoi(w); cnt++; }catch(...){} }
                }
                if(cnt==0){
                    boxRow("  No sleep/hydration data logged yet.", C::bRED, C::DIM+C::WHT);
                } else {
                    kvRow("  Average Sleep:",     to_string(ts/cnt), "hrs/night",   ts/cnt>=7?C::bGRN:C::bRED, C::bRED);
                    kvRow("  Average Hydration:", to_string(tw/cnt), "glasses/day", tw/cnt>=8?C::bGRN:C::bYEL, C::bRED);
                    kvRow("  Days Logged:",       to_string(cnt),    "entries",     C::bCYN, C::bRED);
                }
            }
            boxEmpty(C::bRED);

            // --- Family history ---
            sectionTitle("FAMILY HISTORY", "👨‍👩‍👧", C::bRED);
            boxEmpty(C::bRED);
            {
                ifstream f("family_history.csv");
                string line, u, r, c;
                int cnt=0;
                while(getline(f,line)){
                    stringstream ss(line);
                    getline(ss,u,','); getline(ss,r,','); getline(ss,c,',');
                    if(u==target){
                        boxRowRaw("  "+C::WHT+lpad(r,16)+" — "+c+C::R, C::bRED);
                        cnt++;
                    }
                }
                if(cnt==0) boxRow("  No family history logged yet.", C::bRED, C::DIM+C::WHT);
            }
            boxEmpty(C::bRED);
            panelFooter(C::bRED);

        // ── Option 0: Logout ──────────────────────────────────────
        } else if(ch == 0){
            alertBanner("OK","Admin logged out.");
            break;
        } else {
            alertBanner("WARNING","Invalid choice. Enter 0, 1, or 2.");
        }

        cout << "\n" << C::DIM << "  Press ENTER to continue..." << C::R;
        cin.ignore(); string d; getline(cin, d);
    }
}

// ═══════════════════════════════════════════════════════════════════
// SPLASH SCREEN
// ═══════════════════════════════════════════════════════════════════
void showSplash(){
    cout<<"\033[2J\033[H"; // clear screen
    cout<<"\n\n";
    cout<<C::bBLU<<C::B;
    cout<<"  ██████╗ ██╗ █████╗ ██╗    ██╗███████╗██╗     ██╗     \n";
    cout<<"  ██╔══██╗██║██╔══██╗██║    ██║██╔════╝██║     ██║     \n";
    cout<<"  ██║  ██║██║███████║██║ █╗ ██║█████╗  ██║     ██║     \n";
    cout<<"  ██║  ██║██║██╔══██║██║███╗██║██╔══╝  ██║     ██║     \n";
    cout<<"  ██████╔╝██║██║  ██║╚███╔███╔╝███████╗███████╗███████╗\n";
    cout<<"  ╚═════╝ ╚═╝╚═╝  ╚═╝ ╚══╝╚══╝ ╚══════╝╚══════╝╚══════╝\n";
    cout<<C::R;
    cout<<"\n";
    cout<<C::bCYN<<center("Clinical Diabetes Management System",62)<<C::R<<"\n";
    cout<<C::DIM<<C::WHT<<center("Version 3.0  |  Hospital-Grade Terminal Platform",62)<<C::R<<"\n";
    cout<<C::DIM<<C::WHT<<center(getTimestamp(),62)<<C::R<<"\n\n";
    cout<<C::DIM<<center(rep("━",52),62)<<C::R<<"\n";
    cout<<C::DIM<<C::IT<<center("For use under medical supervision only.",62)<<C::R<<"\n";
    cout<<C::DIM<<center(rep("━",52),62)<<C::R<<"\n\n";
}

// ═══════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════
int main(){
#ifdef _WIN32
    SetConsoleOutputCP(65001);system("");
#endif

    showSplash();
    spinnerDelay("Initializing DiaWell clinical system...",800);

    UserManager auth;
    string activeUser;int loginLevel=0;

    // AUTH LOOP
    while(loginLevel==0){
        panelHeader("SECURE LOGIN PORTAL","DiaWell Clinical System  |  Authentication Required",C::bCYN);
        boxEmpty(); menuItem("1","Login","Access your patient dashboard");
        menuItem("2","Register","Create a new patient account");
        menuItem("0","Exit","Quit DiaWell");
        boxEmpty(); panelFooter();

        prompt("Choice",true);int ch;cin>>ch;
        if(cin.fail()){cin.clear();cin.ignore(10000,'\n');alertBanner("WARNING","Invalid input.");continue;}

        if(ch==1){
            panelHeader("PATIENT LOGIN","",C::bCYN); boxEmpty();
            prompt("Username");string user;cin>>user;
            string pass=getHiddenPassword();
            boxEmpty(); panelFooter();
            spinnerDelay("Verifying credentials...",600);
            loginLevel=auth.loginUser(user,pass);
            if(loginLevel>0){
                activeUser=user;
                auditLog(user,"Login (level "+to_string(loginLevel)+")");
                if(loginLevel==2)alertBanner("WARNING","Admin access granted — "+getTimestamp());
                else             alertBanner("OK","Welcome back, "+user+"! Login successful.");
            }
        }else if(ch==2){
            panelHeader("NEW PATIENT REGISTRATION","",C::bCYN); boxEmpty();
            prompt("Choose Username");string user;cin>>user;
            string pass=getHiddenPassword("Choose Password (min 6 chars)");
            cout<<"  "<<C::DIM<<"Password Strength: "<<pwStrength(pass)<<"\n";
            boxEmpty(); panelFooter();
            auth.registerUser(user,pass);
        }else if(ch==0){
            alertBanner("OK","Thank you for using DiaWell. Stay healthy!");return 0;
        }else alertBanner("WARNING","Please enter 0, 1, or 2.");
    }

    if(loginLevel==2){runAdminPanel(auth);return 0;}

    // PATIENT DASHBOARD
    while(true){
        cout<<"\033[2J\033[H";
        showSplash();
        panelHeader("PATIENT DASHBOARD",
                    "Patient: "+activeUser+"   |   "+getTimestamp(),C::bCYN);
        boxEmpty();
        sectionTitle("CLINICAL MODULES","🏥");
        boxEmpty();
        menuItem("1","Insulin Dosage Calculator",  "Clinical dose computation with IOB & profiles");
        menuItem("2","Log Blood Glucose",           "Record reading & receive emergency alerts");
        menuItem("3","Diet & Nutrition Log",        "Meal tracking, carb totals, daily summary");
        menuItem("4","Family Medical History",      "Hereditary risk record & viewer");
        menuItem("5","DiaBot AI Assistant",         "Clinical chatbot — 10 medical topics");
        menuItem("6","Symptom Tracker",             "Log and review all symptoms");
        menuItem("7","Sleep & Hydration Monitor",   "Wellness metrics with trend analysis");
        menuItem("8","Glucose Trend Analysis",      "Statistical BG overview, TIR & estimated A1c");
        menuItem("9","Patient Health Summary",      "Full integrated health report");
        boxEmpty();
        sectionTitle("SESSION","🔐"); boxEmpty();
        menuItem("0","Logout","End session securely");
        boxEmpty(); panelFooter();

        prompt("Select Module",true);int ch;cin>>ch;
        if(cin.fail()){cin.clear();cin.ignore(10000,'\n');alertBanner("WARNING","Invalid input.");continue;}

        if(ch==1){
            InsulinCalculator calc;calc.showProfiles();
            prompt("Select Profile (A/B/C/D)");char prof;cin>>prof;calc.setProfile(prof);
            int bg,carbs;double ld=0,ha=0;char tr;
            prompt("Current blood glucose (mg/dL)");cin>>bg;
            prompt("Carbs to eat (grams)");cin>>carbs;
            prompt("Took insulin in last 4 hours? (y/n)");cin>>tr;
            if(tr=='y'||tr=='Y'){prompt("Units taken");cin>>ld;prompt("Hours ago (e.g. 1.5)");cin>>ha;}
            calc.calculateDose(bg,carbs,ld,ha);

        }else if(ch==2){
            int s;prompt("Enter blood glucose reading (mg/dL)");cin>>s;
            BloodSugarTracker bst(activeUser,s);bst.logData();bst.checkEmergencyAlert();

        }else if(ch==3){
            panelHeader("DIET & NUTRITION","",C::bGRN); boxEmpty(C::bGRN);
            menuItem("1","Log a Meal","Record food item and carbs");
            menuItem("2","View Daily Totals","Summary by date");
            boxEmpty(C::bGRN); panelFooter(C::bGRN);
            prompt("Choice");int sub;cin>>sub;
            if(sub==1){string meal;int carbs;
                prompt("Meal name");cin.ignore();getline(cin,meal);
                prompt("Carbs (grams)");cin>>carbs;
                DietTracker dt(activeUser,meal,carbs);dt.logData();
            }else{string sd;prompt("Date (YYYY-MM-DD)");cin>>sd;
                DietTracker dt(activeUser,sd,true);dt.calculateDailyCarbs();}

        }else if(ch==4){
            panelHeader("FAMILY HISTORY","",C::bYEL); boxEmpty(C::bYEL);
            menuItem("1","Log Entry","Add family member condition");
            menuItem("2","View History","Display all records");
            boxEmpty(C::bYEL); panelFooter(C::bYEL);
            prompt("Choice");int sub;cin>>sub;
            if(sub==1){string rel,cond;
                prompt("Relation (e.g. Father)");cin>>rel;
                prompt("Condition");cin.ignore();getline(cin,cond);
                FamilyHistory fh(activeUser,rel,cond);fh.saveHistory();
            }else{FamilyHistory fh(activeUser);fh.viewHistory();}

        }else if(ch==5){
            cin.ignore();AIChatbot bot;bot.session(activeUser);

        }else if(ch==6){
            panelHeader("SYMPTOM TRACKER","",C::bYEL); boxEmpty(C::bYEL);
            menuItem("1","Log Symptom","Record a new symptom");
            menuItem("2","View History","All logged symptoms");
            boxEmpty(C::bYEL); panelFooter(C::bYEL);
            prompt("Choice");int sub;cin>>sub;
            if(sub==1){string symp;
                prompt("Describe symptom");cin.ignore();getline(cin,symp);
                SymptomTracker st(activeUser,symp);st.logData();
            }else{SymptomTracker st(activeUser);st.viewSymptoms();}

        }else if(ch==7){
            panelHeader("SLEEP & HYDRATION","",C::bBLU); boxEmpty(C::bBLU);
            menuItem("1","Log Today","Sleep hours and water intake");
            menuItem("2","View Analysis","Trends and wellness insights");
            boxEmpty(C::bBLU); panelFooter(C::bBLU);
            prompt("Choice");int sub;cin>>sub;
            if(sub==1){int s,w;
                prompt("Hours slept");cin>>s;prompt("Glasses of water");cin>>w;
                SleepHydrationTracker sht(activeUser,s,w);sht.logData();
            }else{SleepHydrationTracker sht(activeUser);sht.analyze();}

        }else if(ch==8){
            BloodSugarTracker bst(activeUser);bst.analyzeTrends();

        }else if(ch==9){
            printHealthSummary(activeUser);

        }else if(ch==0){
            auditLog(activeUser,"Logged out.");
            alertBanner("OK","Session ended. Goodbye, "+activeUser+". Stay healthy!");break;
        }else alertBanner("WARNING","Please select 0-9.");

        cout<<"\n"<<C::DIM<<"  Press ENTER to return to dashboard..."<<C::R;
        cin.ignore();string dummy;getline(cin,dummy);
    }
    return 0;
}