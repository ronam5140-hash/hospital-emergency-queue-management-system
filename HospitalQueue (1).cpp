// Hospital Emergency Queue - V10 (the exhibition build: voice, daily report, staff sign-in,
//  welcome screen and public display, on top of V9)
// (permanent patient ID and medical history, living hospital floor, city map with Dijkstra ambulance,
//  vitals triage score, visual waiting room, live vitals monitor, death and the morgue: V3 to V8)
// Data structures: Priority Queue (urgent 1-3) + FIFO Queue (normal 4-5)
//                  + Linked List (all records) + Stack (undo treatment)
// New features: live wait timer, auto-escalation, statistics, undo,
//               edit / remove patient, save & load from patients.txt
// V3 adds:      ambulance animation for critical patients,
//               sound effects (Beep melodies), pulsing critical rows, flash on new patient,
//               animated header (moving shine + ECG line + critical alert), flashing status bar,
//               Sound ON/OFF button
// V4 adds:      (1) Beds and departments: ICU 3 beds, ER 4, Clinic 4, Ward 6 (overflow).
//                   Data structure: fixed ARRAYS of beds inside each Department. If the home
//                   department is full the patient is TRANSFERRED to the Ward; if the Ward is
//                   full too, the patient keeps WAITING in his queue until a bed is free.
//               (2) Live dashboard (right side): bar chart of waiting patients per severity,
//                   bar chart of bed use per department, line chart of the last 2 minutes.
//                   Data structure: RING BUFFER (circular array) that keeps the last 60 samples.
//               (3) Simulation button: creates random patients and treats them automatically,
//                   so the whole system can be demonstrated live. "Clear all" resets everything.
// V5 adds:      (1) Button "Map + Vitals" opens a second window with a city map.
//                   Data structures: GRAPH (adjacency list) + DIJKSTRA (priority_queue as min-heap)
//                   + STACK to rebuild the path. The ambulance drives to the nearest hospital
//                   that has a free bed, and the route is animated on the map.
//               (2) Vitals triage: pulse, blood pressure, temperature and oxygen give points;
//                   the total sets the severity automatically (it can still be changed by hand).
// V7 adds:      (1) A PERMANENT ID that belongs to the PERSON, not to the visit. A man who comes
//                   today and comes back after two years with a different age gets the SAME ID and
//                   still has everything that happened to him before.
//                   Data structures: HASH TABLE with separate chaining (normalized name -> person,
//                   O(1) average) + DIRECT-ADDRESS ARRAY indexed by the permanent ID (O(1) by ID)
//                   + DYNAMIC ARRAY (vector<Visit>) inside every person = his medical history.
//                   The registry lives in a SECOND data file, registry.txt, next to patients.txt,
//                   so the old save / load of the queue keeps working exactly as before.
//               (2) Two new buttons: "ID card" (who is this person, what is his permanent ID) and
//                   "Medical history" (the timeline of every visit: date, age, severity, department,
//                   treatment, outcome). They open a third window, "Patient record".
//               (3) The old ID box is now called "Number": it is the number of ONE visit in the
//                   queue. Search / Edit / Remove still work on that Number, exactly as before.
// V8 adds:      (1) A VISUAL WAITING ROOM: a new strip under the hospital floor where every waiting
//                   patient is a small figure, and where a figure stands IS its place in the queue
//                   (#1 stands at the door). It shows the priority queue and the FIFO queue in the
//                   real treatment order, separated by a dashed line.
//                   Data structure: a small fixed ARRAY of positions (Number -> x). Every 40 ms each
//                   figure moves a quarter of the way to its new place, so the line slides smoothly.
//               (2) A LIVE VITALS MONITOR: click a patient (a row in any of the three lists, or a
//                   figure in the queue line) and a dark monitor window opens with a pulse line that
//                   is redrawn every 40 ms. The heart rate and the amplitude come from the severity,
//                   and a critical patient flashes and beeps (the sound path of the project).
//                   Data structure: RING BUFFER of 480 samples, newest overwrites the oldest.
//               (3) DEATH IS A REAL OUTCOME: a patient who reaches the most critical level and then
//                   waits 60 more seconds dies. He leaves the queue, a black banner says so, a low
//                   tone plays, he is counted in the statistics and he moves to the MORGUE window
//                   (ID, name, time of death, how long he waited). Undo cannot bring him back,
//                   because Undo only undoes a treatment. The monitor shows a flat line.
//               (4) The window is 124 pixels taller for the new strip; nothing else moved.
// V9 adds:      (1) IDLE LIFE: every figure in the queue line breathes, shifts his weight and looks
//                   around, each one on his own rhythm (a different phase per Number). Slow and quiet.
//               (2) THE WALK: when a patient is treated he does not vanish. He walks from his place
//                   in the line to the door, the doctor standing in the doorway raises his hand and
//                   calls him in (a soft chime), and he goes in and disappears. The others then
//                   slide forward to close the gap.
//               (3) STAFF: a rounds nurse walks from bed to bed on the hospital floor, and a doctor
//                   drifts slowly inside his room even when the room is empty.
//               (4) A LIVE CLOCK in the header (time and date, updated once a second).
//               All of it rides on the existing 40 ms timer: a few sin() calls per figure, no new
//               timers, no new threads, so a full queue stays just as responsive as before.
// V10 adds:     (1) THE VOICE: when a patient's turn comes, the system says his number and his name
//                   out loud ("Number 7, Sara. Please go to ICU bed 2") through the speech engine
//                   that ships with Windows (SAPI). Nothing to install; if the machine has no voice,
//                   the call falls back to the chime and still shows on screen and on the display.
//                   A critical arrival is announced too, because he jumps to the front of the queue.
//               (2) THE DAILY REPORT: one button writes Daily_Report_YYYY-MM-DD.html next to the
//                   program and opens it in the browser: every count, every bed, the queue in
//                   treatment order, who was treated, who died, average and longest wait. The same
//                   report is written again when the window closes, so the day is never lost.
//               (3) THE STAFF SIGN-IN: a window before the department opens. doctor / 1234 uses
//                   everything; admin / admin may also clear the whole day. Log out from the main
//                   window without closing the program.
//               (4) THE WELCOME SCREEN: three seconds that say what the program is (click to skip).
//               (5) THE PUBLIC DISPLAY: the board over the door, on a second screen: NOW SERVING in
//                   very large type, then the next five in the real treatment order, live.
//               (6) ROBUSTNESS: every action is appended to events_log.txt, the statistics gained a
//                   line (beds in use, throughput per hour, who is signed in), and F5 / F2 / F9 work
//                   as shortcuts at the exhibition.
// Works in Visual Studio (MSVC): any Win32 / Console C++ project, just paste and Ctrl+F5.

// ===== PART 1: includes and window setup =====
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <string>
#include <queue>
#include <stack>
#include <vector>
#include <map>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdio>              // V7: snprintf for the dates
#include <fstream>
#include <sstream>
#include <cmath>
#include <climits>
#include <functional>
#include <objbase.h>           // V10: CoCreateInstance / CoInitializeEx, for the spoken call-out
#include <shellapi.h>           // V10: ShellExecuteA, to open the daily report in the browser
#include <sapi.h>               // V10: ISpVoice, the speech engine that ships with Windows
#ifndef LBS_NOSELECT
#define LBS_NOSELECT 0x4000L
#endif
using namespace std;

// make the program open as a window (no black console) whatever the project type is
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "ole32.lib")    // V10: the voice (CoCreateInstance)
#pragma comment(lib, "shell32.lib")  // V10: opening the daily report
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(linker, "/ENTRY:mainCRTStartup")

// ===== PART 2: Patient and severity helpers =====
struct Patient {
    int id;              // NUMBER of this visit (the queue number, used by Search / Edit / Remove)
    string name;
    int age;
    int severity;        // 1 = critical (burns, fire, cardiac arrest) ... 5 = minor
    int arrival;         // arrival order (tie-breaker)
    bool treated;
    time_t waitStart;    // when the patient started waiting
    time_t lastEsc;      // when the severity last improved (for auto-escalation)
    long waitSeconds;    // total wait, filled when treated
    int personId;        // V7: PERMANENT ID of the person (the same in every visit)
    int visitIndex;      // V7: which line of that person's medical history this visit is
};

const int ESCALATE_AFTER = 60;   // seconds of waiting before severity improves one level

const char* severityName(int s) {
    switch (s) {
    case 1: return "CRITICAL";
    case 2: return "EMERGENCY";
    case 3: return "URGENT";
    case 4: return "LESS URGENT";
    default: return "MINOR";
    }
}

COLORREF severityColor(int s) {          // background color of each level
    switch (s) {
    case 1: return RGB(214, 40, 57);     // red
    case 2: return RGB(247, 127, 0);     // orange
    case 3: return RGB(255, 214, 10);    // yellow
    case 4: return RGB(112, 201, 120);   // green
    case 5: return RGB(100, 181, 246);   // blue
    default: return RGB(225, 225, 225);  // gray = already treated
    }
}

COLORREF severityText(int s) {           // text color that stays readable
    return (s == 1 || s == 2) ? RGB(255, 255, 255) : RGB(30, 30, 30);
}

string mmss(long secs) {                 // 75 -> "1:15"
    string m = to_string(secs / 60);
    string s = to_string(secs % 60);
    if (s.size() < 2) s = "0" + s;
    return m + ":" + s;
}

// ===== PART 2B: sounds and animation state (NEW) =====
bool soundOn = true;
volatile LONG soundBusy = 0;
int animTick = 0;                 // grows every 40 ms, drives all animations
int statusFlash = 0;              // status bar flash countdown
int newPatientId = 0;             // row that flashes after being added
int newFlashTicks = 0;
int ambulanceX = -1000;           // ambulance position, -1000 = not driving
int criticalWaiting = 0;          // how many unseen critical patients (for the alarm banner)

struct Note { int freq; int ms; };
struct Melody { Note notes[8]; int count; };

DWORD WINAPI soundThread(LPVOID p) {
    Melody* m = (Melody*)p;
    for (int i = 0; i < m->count; i++) {
        if (m->notes[i].freq <= 0) Sleep(m->notes[i].ms);
        else Beep(m->notes[i].freq, m->notes[i].ms);
    }
    delete m;
    InterlockedExchange(&soundBusy, 0);
    return 0;
}

// kind: 0 add normal, 1 add critical (siren), 2 treat, 3 undo, 4 remove, 5 error, 6 escalate,
//       7 saved edit, 8 monitor beep of a critical patient (V8), 9 a patient died (V8),
//       10 a soft chime: a patient is called to the door (V9)
void playSound(int kind) {
    if (!soundOn) return;
    if (InterlockedCompareExchange(&soundBusy, 1, 0) != 0) return;   // one sound at a time
    Melody* m = new Melody();
    m->count = 0;
#define N(f, d) { m->notes[m->count].freq = (f); m->notes[m->count].ms = (d); m->count++; }
    switch (kind) {
    case 0: N(660, 80) N(880, 110) break;
    case 1: N(950, 130) N(650, 130) N(950, 130) N(650, 130) N(950, 130) N(650, 130) break;
    case 2: N(784, 90) N(988, 90) N(1318, 200) break;
    case 3: N(880, 90) N(660, 90) N(440, 160) break;
    case 4: N(500, 90) N(350, 160) break;
    case 5: N(200, 220) break;
    case 6: N(1000, 70) N(0, 40) N(1000, 70) N(0, 40) N(1200, 120) break;
    case 8: N(1400, 70) N(0, 60) break;                        // V8: monitor beep
    case 9: N(320, 300) N(0, 80) N(240, 420) N(0, 120) N(180, 500) break;   // V8: a death
    case 10: N(880, 90) N(0, 50) N(1320, 130) break;                        // V9: the doctor calls him in
    default: N(700, 80) N(900, 80) N(1100, 100) break;
    }
#undef N
    HANDLE h = CreateThread(NULL, 0, soundThread, m, 0, NULL);
    if (h) CloseHandle(h);
    else { delete m; InterlockedExchange(&soundBusy, 0); }
}

COLORREF blend(COLORREF a, COLORREF b, int pct) {       // pct 0 = a, 100 = b
    int r = GetRValue(a) + (GetRValue(b) - GetRValue(a)) * pct / 100;
    int g = GetGValue(a) + (GetGValue(b) - GetGValue(a)) * pct / 100;
    int bl = GetBValue(a) + (GetBValue(b) - GetBValue(a)) * pct / 100;
    return RGB(r, g, bl);
}

int pulsePct() {                                         // 0..100..0 smooth wave
    return (int)(50.0 + 50.0 * sin(animTick * 0.25));
}

// ===== PART 2C: the voice, the session and the event log (V10) =====
// The spoken call-out uses ISpVoice: the speech engine that is already part of Windows, reached
// through COM. Nothing is installed and nothing is downloaded. If the voice is missing on the
// machine, the program falls back to the Beep chime, and the call-out is still written on the
// status bar and on the public display, so the demonstration never stops because of a voice.

static const GUID CLSID_SpVoice_V10 = { 0x96749377, 0x3391, 0x11D2, { 0x9E, 0xE3, 0x00, 0xC0, 0x4F, 0x79, 0x73, 0x96 } };
static const GUID IID_ISpVoice_V10 = { 0x6C44DF74, 0x72B9, 0x4992, { 0xA1, 0xEC, 0xEF, 0x99, 0x6E, 0x04, 0x22, 0xD4 } };

ISpVoice* gVoice = NULL;
bool voiceReady = false;
bool voiceTried = false;
time_t lastVoiceAt = 0;

bool initVoice() {
    if (voiceTried) return voiceReady;      // ask Windows once, then remember the answer
    voiceTried = true;
    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(hr) && hr != RPC_E_CHANGED_MODE) return false;
    hr = CoCreateInstance(CLSID_SpVoice_V10, NULL, CLSCTX_ALL, IID_ISpVoice_V10, (void**)&gVoice);
    if (FAILED(hr) || gVoice == NULL) { gVoice = NULL; return false; }
    gVoice->SetVolume(100);
    gVoice->SetRate(0);                     // -10 .. 10 : a calm, clear speed in a hall
    voiceReady = true;
    return true;
}

// The whole project speaks through this one function. It never blocks the window: SPF_ASYNC
// hands the sentence to the voice and returns immediately.
void speakText(const string& text) {
    if (text.empty()) return;
    if (!soundOn) return;                   // the Sound button silences the voice with the beeps
    if (!initVoice()) { playSound(10); return; }     // no voice here: the chime still calls the patient
    int n = MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, NULL, 0);
    if (n <= 0) return;
    wchar_t* w = new wchar_t[n + 1];
    if (MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, w, n) <= 0) { delete[] w; return; }
    w[n] = 0;
    gVoice->Speak(w, SPF_ASYNC | SPF_PURGEBEFORESPEAK, NULL);   // the newest call wins, no queue of old ones
    delete[] w;
}

// ---- who is signed in (the sign-in screen of PART 17J) ----
string currentUser = "";
string currentRole = "";
string prevUser = "";                   // a session to go back to if the sign-in window is closed
string prevRole = "";
bool isAdmin() { return currentRole == "Administrator"; }

// ---- the windows that live outside the main one ----
HWND hMainWnd = NULL;                   // the main window, created hidden and shown after the sign-in
HWND hDisplay = NULL;                   // the public display (PART 17L)
int currentServingNumber = 0;           // who was called last: the big number on the display
string currentServingName = "";
string currentServingDept = "";
time_t currentServingAt = 0;

string stampNow() {                     // "2026-12-16 19:42:10"
    time_t t = time(NULL);
    struct tm tmv;
    bool ok = false;
#ifdef _MSC_VER
    ok = (localtime_s(&tmv, &t) == 0);
#else
    struct tm* tp = localtime(&t);
    if (tp) { tmv = *tp; ok = true; }
#endif
    if (!ok) return string("-");
    char buf[40];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
        tmv.tm_year + 1900, tmv.tm_mon + 1, tmv.tm_mday, tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
    return string(buf);
}

// The event log. Every action is appended to events_log.txt, so what happened on the machine is
// still there after the window is closed. The daily report is built from the same data.
void logEvent(const string& what) {
    ofstream f("events_log.txt", ios::app);
    if (!f) return;
    f << stampNow() << " | " << (currentUser.empty() ? string("(not signed in)") : currentUser)
        << " | " << what << "\n";
}

// ===== PART 3: Linked List (all records) =====
struct Node { Patient data; Node* next; };

class PatientList {
    Node* head;
public:
    PatientList() : head(NULL) {}
    ~PatientList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
    void add(const Patient& p) {         // insert at the end
        Node* n = new Node{ p, NULL };
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }
    Node* find(int id) {
        for (Node* c = head; c; c = c->next)
            if (c->data.id == id) return c;
        return NULL;
    }
    bool remove(int id) {                // delete one record
        Node* cur = head; Node* prev = NULL;
        while (cur) {
            if (cur->data.id == id) {
                if (prev) prev->next = cur->next;
                else      head = cur->next;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }
    void clear() {                       // delete every record (used by "Clear all")
        while (head) { Node* t = head; head = head->next; delete t; }
    }
    Node* first() { return head; }
private:
    PatientList(const PatientList&);
    PatientList& operator=(const PatientList&);
};

// ===== PART 3B: Ring buffer (history for the dashboard line chart) =====
// A circular array of fixed size 60. When it is full, the newest sample overwrites the oldest.
// push = O(1), reading = O(1) per item, memory never grows.
struct Sample { int waiting; long longestWait; };

class RingBuffer {
public:
    enum { CAP = 60 };
private:
    Sample data[CAP];
    int head;      // index of the OLDEST sample
    int count;     // how many samples are stored (0..CAP)
public:
    RingBuffer() : head(0), count(0) {}
    void push(const Sample& s) {
        if (count < CAP) { data[(head + count) % CAP] = s; count++; }
        else { data[head] = s; head = (head + 1) % CAP; }   // overwrite the oldest
    }
    int size() const { return count; }
    const Sample& at(int i) const { return data[(head + i) % CAP]; }    // i = 0 is the oldest
    void clear() { head = 0; count = 0; }
};

RingBuffer history;
int sampleTick = 0;

// ===== PART 3C: Departments and beds (arrays) =====
const int NDEPT = 4;
const int MAXBEDS = 6;
const int WARD_DEPT = 3;               // overflow department
const int TREAT_SECONDS = 25;          // a patient stays in a bed this long, then is discharged

struct Department {
    const char* name;
    int capacity;                      // number of beds
    int bedPatient[MAXBEDS];           // patient ID in each bed, 0 = bed is free
    time_t bedStart[MAXBEDS];          // when the patient entered the bed
};

Department depts[NDEPT] = {
    { "ICU",    3,{ 0 },{ 0 } },
    { "ER",     4,{ 0 },{ 0 } },
    { "Clinic", 4,{ 0 },{ 0 } },
    { "Ward",   6,{ 0 },{ 0 } }
};

int homeDept(int severity) {           // which department fits this severity
    if (severity <= 2) return 0;       // critical / emergency -> ICU
    if (severity == 3) return 1;       // urgent -> ER
    return 2;                          // 4 and 5 -> Clinic
}

int freeBed(int d) {                   // first free bed in department d, or -1 (linear search over a small array)
    for (int i = 0; i < depts[d].capacity; i++)
        if (depts[d].bedPatient[i] == 0) return i;
    return -1;
}

int usedBeds(int d) {
    int c = 0;
    for (int i = 0; i < depts[d].capacity; i++)
        if (depts[d].bedPatient[i] != 0) c++;
    return c;
}

// Try the home department first. If it is full, transfer to the Ward. If that is full too, return false.
bool assignBed(int id, int severity, int& d, int& b, bool& transferred) {
    transferred = false;
    d = homeDept(severity);
    b = freeBed(d);
    if (b < 0) { d = WARD_DEPT; b = freeBed(d); transferred = true; }
    if (b < 0) return false;                                  // everything is full: patient keeps waiting
    depts[d].bedPatient[b] = id;
    depts[d].bedStart[b] = time(NULL);
    return true;
}

void freeBedOf(int id) {               // empty the bed that holds this patient (used by Undo)
    for (int d = 0; d < NDEPT; d++)
        for (int i = 0; i < depts[d].capacity; i++)
            if (depts[d].bedPatient[i] == id) depts[d].bedPatient[i] = 0;
}

string bedLabel(int id) {              // "ICU bed 2" or "" if the patient is not in a bed
    for (int d = 0; d < NDEPT; d++)
        for (int i = 0; i < depts[d].capacity; i++)
            if (depts[d].bedPatient[i] == id) return string(depts[d].name) + " bed " + to_string(i + 1);
    return "";
}

void resetBeds() {
    for (int d = 0; d < NDEPT; d++)
        for (int i = 0; i < MAXBEDS; i++) { depts[d].bedPatient[i] = 0; depts[d].bedStart[i] = 0; }
}

// simulation state
bool simOn = false;
int simAddCounter = 0;
int simTreatCounter = 0;
const int SIM_ADD_TICKS = 50;          // 50 x 40 ms = a new patient every 2 seconds
const int SIM_TREAT_TICKS = 40;        // 40 x 40 ms = try to treat the next patient every 1.6 seconds

// ===== PART 3D: permanent patient registry (V7) =====
// THE IDEA: a visit is not a person.
//   * The queue needs a NUMBER for every visit (Number 1, 2, 3 ... and after "Clear all" it starts again).
//   * The hospital needs ONE permanent ID for every human being, kept for life.
// A returning patient keeps his ID, and the whole history of his old visits comes with it.
//
// Data structures used here, and what each one is doing:
//   1) HASH TABLE with separate chaining (bucket[] = array of 101 heads of chains):
//      key = the normalized name, value = a chain (linked list) of persons.
//      find(name): hash the name -> jump straight to its bucket -> walk the short chain.
//      O(1) on average, and it is what stops the same person from getting a second ID.
//   2) DIRECT-ADDRESS ARRAY byId: index = the permanent ID, value = the person.
//      find(id) is one array access, O(1).
//   3) DYNAMIC ARRAY (vector<Visit>) inside every person: his medical history, oldest first.
//      push_back = O(1) amortized, reading visit i = O(1).
//   4) The whole registry is written to registry.txt (a second data file, next to patients.txt)
//      so identity and history survive closing the program.
//   5) Two different people CAN have the same name. The name alone is then not enough, so the
//      program never guesses: it shows their IDs and asks which one (the Person ID box).
//      Same name + same ID = always the same person, with the same history.

const int HASH_BUCKETS = 101;                  // prime number -> fewer collisions

struct Visit {                                 // one visit = one line in the medical history
    time_t when;                               // date and time of the visit
    int age;                                   // the age on that day
    int severity;                              // 1..5
    int number;                                // the queue Number this visit had (Number 34, 35 ...)
    string department;                         // ICU / ER / Clinic / Ward
    string treatment;                          // what was done
    string outcome;                            // how it ended
};

struct PersonRec {                                // a real human being (permanent identity)
    int id;                                    // PERMANENT ID: never reused, never changed
    string name;                               // the name as it was typed the first time
    string key;                                // normalized name = the hash key
    int ageFirst;                              // age on the first visit
    time_t firstVisit;
    time_t lastVisit;
    int visits;                                // how many visits (== history.size())
    vector<Visit> history;                     // medical history, oldest first (dynamic array)
    PersonRec* next;                              // next person in the same hash bucket
};

string normalizeName(const string& s) {        // "  Ahmed   HASSAN " -> "ahmed hassan"
    string out;
    bool space = false;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == ' ' || c == '\t') { space = true; continue; }
        if (space && !out.empty()) out += ' ';
        space = false;
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        out += c;
    }
    return out;
}

string cleanName(const string& s) {            // trim the spaces, and no '|' (the file separator)
    size_t a = s.find_first_not_of(" \t");
    size_t b = s.find_last_not_of(" \t");
    if (a == string::npos) return "";
    string t = s.substr(a, b - a + 1);
    for (size_t i = 0; i < t.size(); i++) if (t[i] == '|') t[i] = ' ';
    return t;
}

string formatDate(time_t t) {                  // -> "01 Dec 2024"
    struct tm tmv;
    bool ok = false;
#ifdef _MSC_VER
    ok = (localtime_s(&tmv, &t) == 0);
#else
    struct tm* tp = localtime(&t);
    if (tp) { tmv = *tp; ok = true; }
#endif
    if (!ok) return "-";
    static const char* months[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                      "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    char buf[40];
    snprintf(buf, sizeof(buf), "%02d %s %d", tmv.tm_mday, months[tmv.tm_mon], tmv.tm_year + 1900);
    return string(buf);
}

string formatDateTime(time_t t) {              // -> "01 Dec 2024  14:32"
    struct tm tmv;
    bool ok = false;
#ifdef _MSC_VER
    ok = (localtime_s(&tmv, &t) == 0);
#else
    struct tm* tp = localtime(&t);
    if (tp) { tmv = *tp; ok = true; }
#endif
    if (!ok) return "-";
    char buf[40];
    snprintf(buf, sizeof(buf), "%02d:%02d", tmv.tm_hour, tmv.tm_min);
    return formatDate(t) + "  " + string(buf);
}

class PersonTable {
    PersonRec* bucket[HASH_BUCKETS];              // 1) the hash table (array of chains)
    vector<PersonRec*> byId;                      // 2) direct-address array: byId[id] = person
    vector<PersonRec*> order;                     // every person in insertion order (save / list)
public:
    PersonTable() {
        for (int i = 0; i < HASH_BUCKETS; i++) bucket[i] = NULL;
        byId.push_back(NULL);                  // index 0 is not used
    }
    ~PersonTable() { clear(); }

    unsigned int hashKey(const string& key) const {           // djb2 string hash
        unsigned int h = 5381;
        for (size_t i = 0; i < key.size(); i++)
            h = ((h << 5) + h) + (unsigned char)key[i];       // h * 33 + c
        return h % HASH_BUCKETS;
    }

    vector<PersonRec*> findByKey(const string& key) {            // every person with this name
        vector<PersonRec*> hits;
        for (PersonRec* p = bucket[hashKey(key)]; p; p = p->next)
            if (p->key == key) hits.push_back(p);
        return hits;
    }

    PersonRec* findById(int id) {                                // O(1): one array access
        if (id <= 0 || id >= (int)byId.size()) return NULL;
        return byId[id];
    }

    PersonRec* create(const string& name, const string& key, int age, time_t when, int id) {
        PersonRec* p = new PersonRec;
        p->id = id;
        p->name = name;
        p->key = key;
        p->ageFirst = age;
        p->firstVisit = when;
        p->lastVisit = when;
        p->visits = 0;
        unsigned int b = hashKey(key);
        p->next = bucket[b];                                  // insert at the head of the chain
        bucket[b] = p;
        while ((int)byId.size() <= id) byId.push_back(NULL);
        byId[id] = p;
        order.push_back(p);
        return p;
    }

    void renamePerson(PersonRec* p, const string& newName, const string& newKey) {
        unsigned int b = hashKey(p->key);                 // unlink it from its old chain
        PersonRec** pp = &bucket[b];
        while (*pp) {
            if (*pp == p) { *pp = p->next; break; }
            pp = &(*pp)->next;
        }
        p->name = newName;
        p->key = newKey;
        unsigned int nb = hashKey(newKey);                // link it into the chain of the new key
        p->next = bucket[nb];
        bucket[nb] = p;
    }

    int maxId() {
        int m = 0;
        for (size_t i = 0; i < order.size(); i++) if (order[i]->id > m) m = order[i]->id;
        return m;
    }
    int count() const { return (int)order.size(); }
    const vector<PersonRec*>& all() const { return order; }

    void clear() {
        for (size_t i = 0; i < order.size(); i++) delete order[i];
        order.clear();
        byId.clear();
        byId.push_back(NULL);
        for (int i = 0; i < HASH_BUCKETS; i++) bucket[i] = NULL;
    }
private:
    PersonTable(const PersonTable&);
    PersonTable& operator=(const PersonTable&);
};

PersonTable registry;                          // every person the hospital has ever seen
int nextPersonId = 1;                          // the next PERMANENT ID to give to a new person

// ---- registry.txt: the permanent memory on disk ----
// P|id|name|ageFirst|firstVisit|lastVisit                     one line per person
// V|id|when|age|severity|department|treatment|outcome|number   one line per visit, after its person
void registrySave() {
    ofstream f("registry.txt");
    if (!f) return;
    f << "# Hospital Emergency Queue - permanent registry (P = person, V = one visit)\n";
    const vector<PersonRec*>& all = registry.all();
    for (size_t i = 0; i < all.size(); i++) {
        PersonRec* p = all[i];
        f << "P|" << p->id << '|' << p->name << '|' << p->ageFirst << '|'
            << (long long)p->firstVisit << '|' << (long long)p->lastVisit << '\n';
        for (size_t v = 0; v < p->history.size(); v++) {
            const Visit& x = p->history[v];
            f << "V|" << p->id << '|' << (long long)x.when << '|' << x.age << '|' << x.severity << '|'
                << x.department << '|' << x.treatment << '|' << x.outcome << '|' << x.number << '\n';
        }
    }
}

void registryLoad() {
    registry.clear();
    nextPersonId = 1;
    ifstream f("registry.txt");
    if (!f) return;
    string line;
    while (getline(f, line)) {
        if (line.size() < 3 || line[0] == '#') continue;
        stringstream ss(line);
        string kind, part;
        getline(ss, kind, '|');
        if (kind == "P") {
            getline(ss, part, '|'); int id = atoi(part.c_str());
            string name; getline(ss, name, '|');
            getline(ss, part, '|'); int age = atoi(part.c_str());
            getline(ss, part, '|'); time_t first = (time_t)atoll(part.c_str());
            getline(ss, part, '|'); time_t last = (time_t)atoll(part.c_str());
            if (id <= 0 || name.empty() || registry.findById(id)) continue;
            PersonRec* p = registry.create(name, normalizeName(name), age, first, id);
            p->lastVisit = last;
            if (id >= nextPersonId) nextPersonId = id + 1;
        }
        else if (kind == "V") {
            getline(ss, part, '|'); int id = atoi(part.c_str());
            PersonRec* p = registry.findById(id);
            if (!p) continue;
            Visit v;
            getline(ss, part, '|'); v.when = (time_t)atoll(part.c_str());
            getline(ss, part, '|'); v.age = atoi(part.c_str());
            getline(ss, part, '|'); v.severity = atoi(part.c_str());
            getline(ss, v.department, '|');
            getline(ss, v.treatment, '|');
            getline(ss, v.outcome, '|');
            v.number = 0;
            if (getline(ss, part, '|') && !part.empty()) v.number = atoi(part.c_str());
            if (v.severity < 1 || v.severity > 5) v.severity = 3;
            p->history.push_back(v);
        }
    }
    const vector<PersonRec*>& all = registry.all();
    for (size_t i = 0; i < all.size(); i++) {
        PersonRec* p = all[i];
        p->visits = (int)p->history.size();
        if (!p->history.empty()) {
            p->firstVisit = p->history[0].when;
            p->ageFirst = p->history[0].age;
            p->lastVisit = p->history[p->history.size() - 1].when;
        }
    }
}

// the history line that belongs to THIS visit of the queue (NULL if the registry was deleted)
Visit* currentVisit(const Patient& p) {
    PersonRec* per = registry.findById(p.personId);
    if (!per) return NULL;
    if (p.visitIndex < 0 || p.visitIndex >= (int)per->history.size()) return NULL;
    return &per->history[p.visitIndex];
}

// ===== PART 4: Priority Queue rule =====
struct Compare {
    bool operator()(const Patient& a, const Patient& b) const {
        if (a.severity != b.severity) return a.severity > b.severity;  // smaller = more dangerous = first
        return a.arrival > b.arrival;                                  // same severity: older first
    }
};

// ===== PART 5: global data and control IDs =====
PatientList records;
priority_queue<Patient, vector<Patient>, Compare> urgentQ;
queue<Patient> normalQ;
stack<int> treatStack;                    // Stack: IDs in the order they were treated (for Undo)
int nextId = 1;
int arrivalCounter = 0;
int editingId = 0;                        // 0 = adding a new patient, otherwise the ID being edited

enum {
    ID_NAME = 101, ID_AGE, ID_SEV, ID_ADD, ID_TREAT, ID_SEARCHID, ID_SEARCH,
    ID_STATUS, ID_URGENT, ID_NORMAL, ID_ALL, ID_UNDO, ID_EDIT, ID_REMOVE, ID_MUTE, ID_SIM, ID_CLEAR, ID_MAP,
    ID_PERSONID, ID_IDCARD, ID_HISTORY,                   // V7
    ID_MORGUE,                                            // V8
    ID_REPORT, ID_DISPLAY, ID_LOGOUT,                     // V10: report, public display, log out
    ID_LOGIN_USER, ID_LOGIN_PASS, ID_LOGIN_OK, ID_LOGIN_CANCEL   // V10: the sign-in window
};

HWND hName, hAge, hSev, hSearchId, hStatus, hUrgent, hNormal, hAll, hAddBtn, hMuteBtn, hSimBtn;
HWND hPersonId;                                           // V7: the permanent ID box

// V8: the morgue. One DeathRec per patient who died waiting.
// It is a simple vector, saved in morgue.txt next to patients.txt and registry.txt.
struct DeathRec {
    int personId;                        // the permanent ID of the person
    int number;                          // the Number he had in the queue
    string name;
    time_t when;                         // time of death
    long waited;                         // how long he waited, in seconds
};
vector<DeathRec> morgue;
HWND hMorgueBtn = NULL;
HWND hMorgue = NULL;                     // the morgue window, when it is open
int deathBannerTicks = 0;                // the black banner on the queue line after a death
string deathBannerText;
const int DEATH_AFTER = 60;              // critical + 60 more seconds = dead
HFONT fontUI, fontBold, fontTitle, fontBig;
HBRUSH bgBrush, statusBrush;
COLORREF bgColor = RGB(232, 248, 245);       // soft mint
COLORREF statusColor = RGB(255, 255, 255);
COLORREF statusTextColor = RGB(30, 30, 30);
string headerClock = "--:--:--";              // V9: the live clock in the header
string headerDate = "";

// ===== PART 6: small GUI helpers =====
void setStatus(const string& msg, COLORREF bg, COLORREF fg) {
    statusColor = bg;
    statusTextColor = fg;
    statusFlash = 14;                                   // flash animation
    if (statusBrush) DeleteObject(statusBrush);
    statusBrush = CreateSolidBrush(bg);
    SetWindowTextA(hStatus, msg.c_str());
    InvalidateRect(hStatus, NULL, TRUE);
}
void statusOk(const string& m) { setStatus(m, RGB(200, 240, 205), RGB(20, 80, 30)); }
void statusError(const string& m) { setStatus(m, RGB(255, 205, 205), RGB(150, 20, 30)); }
void statusInfo(const string& m) { setStatus(m, RGB(255, 255, 255), RGB(30, 30, 30)); }

HWND make(const char* cls, const char* text, DWORD style, int x, int y, int w, int h,
    HWND parent, int id, DWORD exStyle = 0) {
    HWND c = CreateWindowExA(exStyle, cls, text, WS_CHILD | WS_VISIBLE | style,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(c, WM_SETFONT, (WPARAM)fontUI, TRUE);
    return c;
}

// ===== PART 7: rebuild the two queues from the linked list =====
// After any edit / remove / escalation / undo, this rebuilds the queues
// so they always match the linked list (the single source of truth).
void rebuildQueues() {
    urgentQ = priority_queue<Patient, vector<Patient>, Compare>();
    normalQ = queue<Patient>();
    for (Node* n = records.first(); n; n = n->next) {
        if (n->data.treated) continue;
        if (n->data.severity <= 3) urgentQ.push(n->data);
        else                       normalQ.push(n->data);
    }
}

// ===== PART 8: save and load (patients.txt) =====
void saveAll() {
    ofstream f("patients.txt");
    for (Node* n = records.first(); n; n = n->next) {
        const Patient& p = n->data;
        f << p.id << '|' << p.name << '|' << p.age << '|' << p.severity << '|'
            << p.arrival << '|' << (p.treated ? 1 : 0) << '|'
            << (long long)p.waitStart << '|' << (long long)p.lastEsc << '|'
            << p.waitSeconds << '|' << p.personId << '|' << p.visitIndex << '\n';
    }
    registrySave();                        // V7: the permanent registry is saved at the same time
}

void adoptOldRecords();                // V7: defined right after loadAll
void loadAll() {
    registryLoad();                        // V7: first the permanent registry (persons + histories)
    ifstream f("patients.txt");
    if (!f) { adoptOldRecords(); return; }
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string part;
        Patient p;
        try {
            getline(ss, part, '|'); p.id = atoi(part.c_str());
            getline(ss, p.name, '|');
            getline(ss, part, '|'); p.age = atoi(part.c_str());
            getline(ss, part, '|'); p.severity = atoi(part.c_str());
            getline(ss, part, '|'); p.arrival = atoi(part.c_str());
            getline(ss, part, '|'); p.treated = (part == "1");
            getline(ss, part, '|'); p.waitStart = (time_t)atoll(part.c_str());
            getline(ss, part, '|'); p.lastEsc = (time_t)atoll(part.c_str());
            getline(ss, part, '|'); p.waitSeconds = atol(part.c_str());
            p.personId = 0; p.visitIndex = -1;                  // V7 fields (missing in an old file)
            if (getline(ss, part, '|') && !part.empty()) p.personId = atoi(part.c_str());
            if (getline(ss, part, '|') && !part.empty()) p.visitIndex = atoi(part.c_str());
        }
        catch (...) { continue; }
        if (p.severity < 1 || p.severity > 5 || p.name.empty()) continue;
        records.add(p);
        if (p.id >= nextId) nextId = p.id + 1;
        if (p.arrival > arrivalCounter) arrivalCounter = p.arrival;
    }
    adoptOldRecords();
}

// V7: a patients.txt written by V6 (or a deleted registry.txt) has no permanent ID.
// Every such row gets its person back: by name when the name is unique, otherwise a new person.
void adoptOldRecords() {
    for (Node* n = records.first(); n; n = n->next) {
        Patient& p = n->data;
        if (p.personId > 0 && registry.findById(p.personId)) continue;
        string key = normalizeName(p.name);
        vector<PersonRec*> hits = registry.findByKey(key);
        PersonRec* per = hits.empty() ? registry.create(p.name, key, p.age, p.waitStart, nextPersonId++)
            : hits[0];
        p.personId = per->id;
        p.visitIndex = (int)per->history.size() - 1;
        if (per->history.empty()) {
            Visit v;
            v.when = p.waitStart;
            v.age = p.age;
            v.severity = p.severity;
            v.department = depts[homeDept(p.severity)].name;
            v.treatment = "imported from patients.txt";
            v.outcome = p.treated ? "treated" : "in the queue";
            v.number = p.id;
            per->history.push_back(v);
            per->visits = 1;
            per->ageFirst = p.age;
            per->firstVisit = p.waitStart;
            per->lastVisit = p.waitStart;
            p.visitIndex = 0;
        }
    }
}

// ===== PART 9: refreshLists (redraw the 3 lists) =====
string addItemText(int rank, const Patient& p) {
    string s;
    if (rank > 0) s += "#" + to_string(rank) + "   ";
    s += p.name + "   |   age " + to_string(p.age) + "   |   No. " + to_string(p.id)
        + "   |   ID " + to_string(p.personId)
        + "   |   " + to_string(p.severity) + " " + severityName(p.severity);
    if (p.treated) s += "   |   waited " + mmss(p.waitSeconds);
    else           s += "   |   waiting " + mmss((long)(time(NULL) - p.waitStart));
    return s;
}

void refreshLists() {
    criticalWaiting = 0;
    for (Node* c = records.first(); c; c = c->next)
        if (!c->data.treated && c->data.severity == 1) criticalWaiting++;
    SendMessageA(hUrgent, LB_RESETCONTENT, 0, 0);
    SendMessageA(hNormal, LB_RESETCONTENT, 0, 0);
    SendMessageA(hAll, LB_RESETCONTENT, 0, 0);

    int rank = 1;                                   // treatment order: #1 is treated first
    priority_queue<Patient, vector<Patient>, Compare> tmpU = urgentQ;   // copy so the real queue stays
    while (!tmpU.empty()) {
        Patient p = tmpU.top(); tmpU.pop();
        int i = (int)SendMessageA(hUrgent, LB_ADDSTRING, 0, (LPARAM)addItemText(rank++, p).c_str());
        SendMessageA(hUrgent, LB_SETITEMDATA, i, p.severity | (p.id << 8));
    }
    queue<Patient> tmpN = normalQ;
    while (!tmpN.empty()) {
        Patient p = tmpN.front(); tmpN.pop();
        int i = (int)SendMessageA(hNormal, LB_ADDSTRING, 0, (LPARAM)addItemText(rank++, p).c_str());
        SendMessageA(hNormal, LB_SETITEMDATA, i, p.severity | (p.id << 8));
    }
    for (Node* n = records.first(); n; n = n->next) {
        string bl = bedLabel(n->data.id);
        string tail = "";
        if (n->data.treated) tail = bl.empty() ? string("   |   treated (discharged)") : "   |   in " + bl;
        string s = addItemText(0, n->data) + tail;
        int i = (int)SendMessageA(hAll, LB_ADDSTRING, 0, (LPARAM)s.c_str());
        SendMessageA(hAll, LB_SETITEMDATA, i, (n->data.treated ? 0 : n->data.severity) | (n->data.id << 8));
    }
}

void afterChange() {                    // every mutation ends the same way
    rebuildQueues();
    refreshLists();
    saveAll();
    InvalidateRect(GetParent(hStatus), NULL, FALSE);
}

void clearInputs(HWND hwnd) {
    SetWindowTextA(hName, "");
    SetWindowTextA(hAge, "");
    SetWindowTextA(hPersonId, "");                      // V7: no ID is forced for the next patient
    SendMessageA(hSev, CB_SETCURSEL, 0, 0);
    editingId = 0;
    SetWindowTextA(hAddBtn, "Add patient");
    SetFocus(hName);
}

// ===== PART 9A: register ONE visit (V7) - the single door used by Add, the simulation and the map =====
// 1) look the person up in the hash table by his normalized name
// 2) a name nobody has -> a new PERSON with a new permanent ID
//    a name that is already there -> the SAME permanent ID (a returning patient)
// 3) append one Visit (date, age, severity, department, treatment, outcome) to that person's history
// 4) create one row (one Number) for this visit in the queue, as V6 did
Patient makePatient(const string& name, int age, int severity, int personId, int visitIndex);

bool registerPatient(const string& rawName, int age, int severity, int forcedPersonId,
    Patient& out, bool& returning, string& msg)
{
    string name = cleanName(rawName);
    if (name.empty()) { msg = "Please enter a name."; return false; }
    if (age < 1 || age > 120) { msg = "Please enter a valid age (1-120)."; return false; }
    if (severity < 1 || severity > 5) { msg = "Please choose a severity."; return false; }

    string key = normalizeName(name);
    PersonRec* per = NULL;
    returning = false;

    if (forcedPersonId > 0) {                           // the user typed a permanent ID himself
        per = registry.findById(forcedPersonId);
        if (!per) { msg = "There is no person with ID " + to_string(forcedPersonId) + " yet."; return false; }
        if (per->key != key) {
            msg = "ID " + to_string(forcedPersonId) + " belongs to " + per->name
                + ", not to " + name + ". Check the ID or the name.";
            return false;
        }
        returning = true;
    }
    else {
        vector<PersonRec*> hits = registry.findByKey(key);  // HASH TABLE lookup
        if (hits.size() > 1) {                          // same name, different people: never guess
            msg = to_string((int)hits.size()) + " registered people are called " + name + " (IDs";
            for (size_t i = 0; i < hits.size() && i < 6; i++) msg += " " + to_string(hits[i]->id);
            msg += "). Type the person's ID in the Person ID box, then press Add again.";
            return false;
        }
        if (hits.size() == 1) { per = hits[0]; returning = true; }
    }

    if (per) {                                          // one person cannot wait twice at the same time
        for (Node* n = records.first(); n; n = n->next)
            if (!n->data.treated && n->data.personId == per->id) {
                msg = per->name + " is already waiting as Number " + to_string(n->data.id)
                    + ". Use Edit by Number to change the severity.";
                return false;
            }
    }

    time_t now = time(NULL);
    if (!per) per = registry.create(name, key, age, now, nextPersonId++);   // a brand new person

    Visit v;
    v.when = now;
    v.age = age;
    v.severity = severity;
    v.department = depts[homeDept(severity)].name;      // the department he is going to
    v.treatment = "waiting for a bed";
    v.outcome = "in the queue";
    per->history.push_back(v);                          // dynamic array: one more visit
    per->visits = (int)per->history.size();
    per->lastVisit = now;
    if (per->history.size() == 1) { per->ageFirst = age; per->firstVisit = now; }

    out = makePatient(per->name, age, severity, per->id, (int)per->history.size() - 1);
    per->history[per->history.size() - 1].number = out.id;   // the Number of this visit
    msg = returning
        ? ("Returning patient: permanent ID " + to_string(per->id) + ", visit number "
            + to_string(per->visits) + " of this person.")
        : ("New patient: permanent ID " + to_string(per->id) + ".");
    return true;
}

// ===== PART 9B: create a patient row (used by registerPatient) =====
Patient makePatient(const string& name, int age, int severity, int personId, int visitIndex) {
    Patient p;
    p.name = name;
    p.age = age;
    p.severity = severity;
    p.id = nextId++;                                    // automatic NUMBER of this visit
    p.personId = personId;                              // permanent ID of the person
    p.visitIndex = visitIndex;                          // where this visit sits in his history
    p.arrival = ++arrivalCounter;
    p.treated = false;
    p.waitStart = time(NULL);
    p.lastEsc = p.waitStart;
    p.waitSeconds = 0;
    records.add(p);                                     // Linked List: every visit of today
    return p;
}

void addRandomPatient() {                               // simulation: one random patient
    static const char* firsts[] = { "Ahmed", "Mona", "Omar", "Salma", "Youssef", "Nour",
                                    "Khaled", "Hana", "Mostafa", "Laila", "Karim", "Dina" };
    static const char* lasts[] = { "Hassan", "Ali", "Mahmoud", "Ibrahim", "Saeed",
                                    "Adel", "Fathy", "Nabil", "Samir", "Gamal" };
    int age = 3 + rand() % 85;
    int r = rand() % 100;                               // more minor cases than critical ones, like real life
    int sev = (r < 8) ? 1 : (r < 25) ? 2 : (r < 50) ? 3 : (r < 78) ? 4 : 5;
    for (int tries = 0; tries < 8; tries++) {           // the registry may already know the name
        string name = string(firsts[rand() % 12]) + " " + lasts[rand() % 10];
        Patient p; bool returning = false; string msg;
        if (!registerPatient(name, age, sev, 0, p, returning, msg)) continue;
        if (sev == 1 && ambulanceX <= -500) ambulanceX = -100;  // ambulance only if not already driving
        newPatientId = p.id; newFlashTicks = 30;
        afterChange();
        return;
    }
}

// ===== PART 10: Add patient / Save edit =====
void onAdd(HWND hwnd) {
    char buf[256];
    GetWindowTextA(hName, buf, 256);
    string name = buf;
    size_t a = name.find_first_not_of(" \t");
    size_t b = name.find_last_not_of(" \t");
    name = (a == string::npos) ? "" : name.substr(a, b - a + 1);
    if (name.empty()) { playSound(5); statusError("Please enter a name."); return; }
    for (size_t i = 0; i < name.size(); i++) if (name[i] == '|') name[i] = ' ';

    GetWindowTextA(hAge, buf, 256);
    int age = atoi(buf);
    if (age < 1 || age > 120) { playSound(5); statusError("Please enter a valid age (1-120)."); return; }

    int sel = (int)SendMessageA(hSev, CB_GETCURSEL, 0, 0);
    if (sel < 0) { statusError("Please choose a severity."); return; }

    if (editingId != 0) {                              // ---- save an edit ----
        Node* n = records.find(editingId);
        if (!n) { statusError("That patient no longer exists."); clearInputs(hwnd); return; }
        // V7: the name belongs to the PERSON, so correcting it here corrects the registry too
        PersonRec* per = registry.findById(n->data.personId);
        if (per && per->name != name) {
            string nk = normalizeName(name);
            vector<PersonRec*> clash = registry.findByKey(nk);
            for (size_t i = 0; i < clash.size(); i++)
                if (clash[i]->id != per->id) {
                    playSound(5);
                    statusError("ID " + to_string(clash[i]->id) + " is already called " + name
                        + ". Choose another name.");
                    return;
                }
            registry.renamePerson(per, name, nk);      // re-hash, because the key changed
        }
        n->data.name = name;
        n->data.age = age;
        if (n->data.severity != sel + 1) {
            n->data.severity = sel + 1;
            n->data.lastEsc = time(NULL);              // restart escalation from the new level
            Visit* v = currentVisit(n->data);          // the history line of this visit follows it
            if (v) v->severity = n->data.severity;
        }
        afterChange();
        playSound(7);
        newPatientId = editingId; newFlashTicks = 30;
        statusOk("Saved. Number " + to_string(editingId) + " (ID " + to_string(n->data.personId) + ") updated.");
        clearInputs(hwnd);
        return;
    }

    // ---- V7: the PERSON is looked up first, then the visit is added ----
    int forced = 0;
    GetWindowTextA(hPersonId, buf, 256);
    if (buf[0]) forced = atoi(buf);

    Patient p; bool returning = false; string msg;
    if (!registerPatient(name, age, sel + 1, forced, p, returning, msg)) {
        playSound(5); statusError(msg); return;
    }
    if (p.severity == 1) ambulanceX = -100;                 // start the ambulance animation
    playSound(p.severity == 1 ? 1 : 0);                     // siren for critical, soft chime otherwise
    newPatientId = p.id; newFlashTicks = 30;                // the new row flashes

    afterChange();
    setStatus("Number " + to_string(p.id) + "  |  ID " + to_string(p.personId) + "  |  " + p.name
        + (returning ? "  (returning patient)" : "  (new patient)")
        + "  |  " + severityName(p.severity),
        severityColor(p.severity), severityText(p.severity));
    logEvent(string("ADD     Number ") + to_string(p.id) + " (" + p.name + "), severity "
        + severityName(p.severity) + (returning ? ", returning patient" : ", new patient"));
    if (p.severity == 1)
        speakText("Critical patient. Number " + to_string(p.id) + ", " + p.name
            + ", moved to the front of the queue.");
    if (hDisplay) InvalidateRect(hDisplay, NULL, TRUE);
    clearInputs(hwnd);
}

// ===== PART 11: Treat next patient (now needs a free bed) =====
// quiet = true is used by the simulation (no sounds, no error messages).
bool treatNext(bool quiet) {
    Patient p;
    bool fromUrgent;
    if (!urgentQ.empty()) { p = urgentQ.top();   fromUrgent = true; }     // look at the front, do not remove yet
    else if (!normalQ.empty()) { p = normalQ.front(); fromUrgent = false; }
    else { if (!quiet) { playSound(5); statusInfo("No patients waiting."); } return false; }

    int d, b;
    bool transferred;
    if (!assignBed(p.id, p.severity, d, b, transferred)) {      // no bed anywhere: he stays in the queue
        if (!quiet) {
            playSound(5);
            statusError("No free bed for " + p.name + " (ID " + to_string(p.id) + "). He keeps waiting until a bed is free.");
        }
        return false;
    }
    if (fromUrgent) urgentQ.pop(); else normalQ.pop();          // bed found: now remove from the queue

    Node* n = records.find(p.id);
    if (n) {
        n->data.treated = true;
        n->data.waitSeconds = (long)(time(NULL) - n->data.waitStart);
    }
    treatStack.push(p.id);                              // Stack: remember who was treated last
    if (n) {                                            // V7: complete this line of the medical history
        Visit* v = currentVisit(n->data);
        if (v) {
            v->department = depts[d].name;
            v->treatment = string("treated in ") + depts[d].name + " bed " + to_string(b + 1)
                + (transferred ? " (transferred)" : "");
            v->outcome = "under treatment";
        }
    }
    if (!quiet) playSound(2);
    afterChange();
    string where = string(depts[d].name) + " bed " + to_string(b + 1);
    setStatus("Now treating: " + p.name + "  (Number " + to_string(p.id) + ", ID "
        + to_string(p.personId) + ", " + severityName(p.severity)
        + ", waited " + mmss(n ? n->data.waitSeconds : 0) + ")  ->  " + where
        + (transferred ? "  (transferred: home department is full)" : ""),
        severityColor(p.severity), severityText(p.severity));
    // ---- V10: the call-out. The patient's turn has come, so the system says his name ----
    currentServingNumber = p.id;
    currentServingName = p.name;
    currentServingDept = where;
    currentServingAt = time(NULL);
    {
        time_t nowV = time(NULL);
        // the simulation can call a patient every 1.6 s, so it speaks only when the voice is free;
        // a real click always speaks
        if (!quiet || nowV - lastVoiceAt >= 6) {
            lastVoiceAt = nowV;
            speakText("Number " + to_string(p.id) + ", " + p.name + ". Please go to " + where + ".");
        }
    }
    logEvent("CALL    Number " + to_string(p.id) + " (" + p.name + ") -> " + where);
    if (hDisplay) InvalidateRect(hDisplay, NULL, TRUE);
    return true;
}

void onTreat() { treatNext(false); }

// ===== PART 12: Undo last treatment (Stack) =====
void onUndo() {
    while (!treatStack.empty()) {
        int id = treatStack.top(); treatStack.pop();
        Node* n = records.find(id);
        if (!n || !n->data.treated) continue;           // skip records that were removed
        freeBedOf(id);                                  // give the bed back
        n->data.treated = false;
        n->data.waitStart = time(NULL);                 // starts waiting again from now
        n->data.lastEsc = n->data.waitStart;
        Visit* v = currentVisit(n->data);               // V7: the history line goes back to "waiting"
        if (v) { v->treatment = "treatment undone"; v->outcome = "waiting again"; }
        playSound(3);
        newPatientId = id; newFlashTicks = 30;
        afterChange();
        logEvent("UNDO    Number " + to_string(id) + " (" + n->data.name + ") is waiting again");
        statusOk("Undo: " + n->data.name + " (Number " + to_string(id) + ", ID "
            + to_string(n->data.personId) + ") is waiting again.");
        return;
    }
    statusInfo("Nothing to undo.");
}

// ===== PART 13: Search by Number (the number of one visit) =====
bool readIdBox(int& id) {
    char buf[64];
    GetWindowTextA(hSearchId, buf, 64);
    string t = buf;
    if (t.empty()) { playSound(5); statusError("Type a patient ID in the ID box first."); return false; }
    id = atoi(t.c_str());
    return true;
}

void onSearch() {
    int id;
    if (!readIdBox(id)) return;
    Node* n = records.find(id);                         // walks the list: O(n)
    if (n) {
        PersonRec* per = registry.findById(n->data.personId);       // V7: O(1) by permanent ID
        string who = "  |  ID " + to_string(n->data.personId);
        if (per) who += " (" + to_string(per->visits) + " visit(s), first " + formatDate(per->firstVisit) + ")";
        statusOk("Number " + to_string(id) + ": " + n->data.name + ", age " + to_string(n->data.age)
            + ", severity " + to_string(n->data.severity) + " (" + severityName(n->data.severity) + ")"
            + who + ", "
            + (n->data.treated ? "treated after waiting " + mmss(n->data.waitSeconds)
                : "waiting " + mmss((long)(time(NULL) - n->data.waitStart))));
    }
    else
        statusError("Not found.");
}

// ===== PART 14: Edit patient (loads the data into the input fields) =====
void onEdit(HWND hwnd) {
    int id;
    if (!readIdBox(id)) return;
    Node* n = records.find(id);
    if (!n) { statusError("Not found."); return; }
    if (n->data.treated) { statusError("That patient was already treated and cannot be edited."); return; }

    SetWindowTextA(hName, n->data.name.c_str());
    SetWindowTextA(hAge, to_string(n->data.age).c_str());
    SendMessageA(hSev, CB_SETCURSEL, n->data.severity - 1, 0);
    editingId = id;
    SetWindowTextA(hAddBtn, "Save edit");
    statusInfo("Editing Number " + to_string(id) + " (ID " + to_string(n->data.personId)
        + "). Change the fields, then press Save edit.");
    SetFocus(hName);
}

// ===== PART 15: Remove patient =====
void onRemove(HWND hwnd) {
    int id;
    if (!readIdBox(id)) return;
    Node* n = records.find(id);
    if (!n) { statusError("Not found."); return; }
    if (n->data.treated) { statusError("That patient was already treated and cannot be removed."); return; }
    string name = n->data.name;
    int personId = n->data.personId;
    records.remove(id);
    if (editingId == id) clearInputs(hwnd);
    playSound(4);
    afterChange();
    logEvent("REMOVE  Number " + to_string(id) + " (" + name + "), person ID " + to_string(personId));
    statusOk("Removed " + name + " (Number " + to_string(id) + ") from the queue. The medical history of ID "
        + to_string(personId) + " stays in the registry.");
}

// ===== PART 16: timer: live wait display + auto-escalation + discharge + history =====
void takeSample();                                      // defined after the statistics (part 17)
int killPatientsWaitingTooLong();                       // V8: defined in part 17H
DeathRec* findDeath(int number, int personId);          // V8: defined in part 17H
void morgueSave();                                      // V8: defined in part 17H
void updateMorgueButton();                              // V8: defined in part 17H
string hhmmss(time_t t);                                // V8: defined in part 17H

void onTimer(HWND hwnd) {
    time_t now = time(NULL);

    int discharged = 0;                                 // patients whose treatment time is over leave the bed
    for (int d = 0; d < NDEPT; d++)
        for (int i = 0; i < depts[d].capacity; i++)
            if (depts[d].bedPatient[i] != 0 && now - depts[d].bedStart[i] >= TREAT_SECONDS) {
                Node* bn = records.find(depts[d].bedPatient[i]);        // V7: close his history line
                if (bn) {
                    Visit* v = currentVisit(bn->data);
                    if (v) v->outcome = "discharged after " + mmss((long)(now - depts[d].bedStart[i]))
                        + " in " + depts[d].name;
                }
                if (bn) logEvent("LEAVE   Number " + to_string(bn->data.id) + " (" + bn->data.name
                    + ") finished treatment in " + depts[d].name);
                depts[d].bedPatient[i] = 0;
                discharged++;
            }
    if (discharged > 0) {
        saveAll();                                      // the outcome of those visits changed
        statusOk(to_string(discharged) + " patient(s) finished treatment and left. Bed(s) free again.");
    }

    int escalated = 0;
    for (Node* n = records.first(); n; n = n->next) {
        Patient& p = n->data;
        if (p.treated || p.severity <= 1) continue;
        if (now - p.lastEsc >= ESCALATE_AFTER) {        // waited too long: one level more urgent
            p.severity--;
            p.lastEsc = now;
            escalated++;
        }
    }
    if (escalated > 0) {
        playSound(6);
        rebuildQueues();
        saveAll();
        setStatus(to_string(escalated) + " patient(s) waited " + to_string(ESCALATE_AFTER)
            + "s and became more urgent.", RGB(255, 235, 190), RGB(120, 60, 0));
    }
    int died = killPatientsWaitingTooLong();            // V8: critical + 60 s = dead
    if (died > 0) {
        playSound(9);
        rebuildQueues();
        saveAll();                                      // patients.txt + registry.txt (the history line)
        morgueSave();                                   // morgue.txt
        updateMorgueButton();
        if (hMorgue) InvalidateRect(hMorgue, NULL, TRUE);
        if (died == 1) {
            const DeathRec& d = morgue.back();
            deathBannerText = "DIED: " + d.name + "  (Number " + to_string(d.number)
                + ", ID " + to_string(d.personId) + ")  -  moved to the morgue";
        }
        else {
            deathBannerText = to_string(died) + " patients died in the queue  -  moved to the morgue";
        }
        deathBannerTicks = 100;                         // about 4 seconds
        statusError(to_string(died) + " patient(s) died waiting in the queue. "
            "Critical + " + to_string(DEATH_AFTER) + " more seconds = death. Open the Morgue to see the record.");
    }
    {                                                   // V9: the live clock (once a second is enough)
        time_t nowT = time(NULL);
        struct tm tmv;
        bool ok = false;
#ifdef _MSC_VER
        ok = (localtime_s(&tmv, &nowT) == 0);
#else
        struct tm* tp = localtime(&nowT);
        if (tp) { tmv = *tp; ok = true; }
#endif
        if (ok) {
            char buf[40];
            snprintf(buf, sizeof(buf), "%02d:%02d:%02d", tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
            headerClock = buf;
            snprintf(buf, sizeof(buf), "%02d / %02d / %d", tmv.tm_mday, tmv.tm_mon + 1, tmv.tm_year + 1900);
            headerDate = buf;
        }
    }
    sampleTick++;
    if (sampleTick % 2 == 0) takeSample();              // one history point every 2 seconds
    refreshLists();                                     // makes the waiting clock tick
    RECT st = { 0, 618, 980, 692 };
    InvalidateRect(hwnd, &st, FALSE);                   // repaints the statistics
    RECT dash = { 980, 226, 1320, 692 };
    InvalidateRect(hwnd, &dash, FALSE);                 // repaints the dashboard
}

// ===== PART 17: statistics =====
struct Stats {
    int waiting = 0, treated = 0;
    int perSev[6] = { 0, 0, 0, 0, 0, 0 };
    long sumWaitTreated = 0;
    long maxWait = 0;
    string maxWaitName = "-";
};

Stats computeStats() {
    Stats st;
    time_t now = time(NULL);
    for (Node* n = records.first(); n; n = n->next) {
        const Patient& p = n->data;
        if (p.treated) {
            st.treated++;
            st.sumWaitTreated += p.waitSeconds;
        }
        else {
            st.waiting++;
            st.perSev[p.severity]++;
            long w = (long)(now - p.waitStart);
            if (w > st.maxWait) { st.maxWait = w; st.maxWaitName = p.name; }
        }
    }
    return st;
}

void drawStats(HDC dc) {
    Stats st = computeStats();
    string line1 = "Waiting: " + to_string(st.waiting)
        + "      Treated: " + to_string(st.treated)
        + "      Average wait: " + (st.treated ? mmss(st.sumWaitTreated / st.treated) : string("-"))
        + "      Longest waiting: " + (st.waiting ? st.maxWaitName + " (" + mmss(st.maxWait) + ")" : string("-"))
        + "      Died: " + to_string((int)morgue.size());
    string line2 = "Critical: " + to_string(st.perSev[1])
        + "    Emergency: " + to_string(st.perSev[2])
        + "    Urgent: " + to_string(st.perSev[3])
        + "    Less urgent: " + to_string(st.perSev[4])
        + "    Minor: " + to_string(st.perSev[5]);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(0, 90, 82));
    HGDIOBJ oldF = SelectObject(dc, fontBold);
    TextOutA(dc, 20, 628, line1.c_str(), (int)line1.size());
    int x = 20;
    for (int s = 1; s <= 5; s++) {
        string part = string(severityName(s)) + ": " + to_string(st.perSev[s]) + "    ";
        SetTextColor(dc, severityColor(s));
        TextOutA(dc, x, 654, part.c_str(), (int)part.size());
        x += (int)part.size() * 9;
    }
    // V10: one more line: beds, throughput and who is signed in
    {
        int bedsTotal = 0, bedsUsedNow = 0;
        for (int d = 0; d < NDEPT; d++) { bedsTotal += depts[d].capacity; bedsUsedNow += usedBeds(d); }
        time_t first = 0;
        for (Node* n = records.first(); n; n = n->next)
            if (first == 0 || n->data.waitStart < first) first = n->data.waitStart;
        long hours = first ? (long)((time(NULL) - first) / 3600) + 1 : 1;
        string line3 = "In beds: " + to_string(bedsUsedNow) + " / " + to_string(bedsTotal)
            + "      Free beds: " + to_string(bedsTotal - bedsUsedNow)
            + "      Treated per hour: " + to_string(st.treated / hours)
            + "      Signed in: " + (currentRole.empty() ? string("-") : currentRole);
        SetTextColor(dc, RGB(90, 110, 105));
        SelectObject(dc, fontUI);
        TextOutA(dc, 20, 676, line3.c_str(), (int)line3.size());
        SelectObject(dc, fontBold);
    }
    (void)line2;
    SelectObject(dc, oldF);
}

// ===== PART 17B: live dashboard (right side) =====
void takeSample() {
    Stats st = computeStats();
    Sample s;
    s.waiting = st.waiting;
    s.longestWait = st.maxWait;
    history.push(s);                                    // Ring buffer
}

const int DASH_X = 980, DASH_Y = 226, DASH_W = 340, DASH_H = 466;

void fillBox(HDC dc, int l, int t, int r, int b, COLORREF c) {
    RECT rc = { l, t, r, b };
    HBRUSH br = CreateSolidBrush(c);
    FillRect(dc, &rc, br);
    DeleteObject(br);
}

void textAt(HDC dc, int x, int y, const string& s, COLORREF c, HFONT f) {
    SetTextColor(dc, c);
    HGDIOBJ o = SelectObject(dc, f);
    TextOutA(dc, x, y, s.c_str(), (int)s.size());
    SelectObject(dc, o);
}

void drawCard(HDC dc, int l, int t, int r, int b, const char* title) {
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(170, 215, 208));
    HBRUSH br = CreateSolidBrush(RGB(255, 255, 255));
    HGDIOBJ op = SelectObject(dc, pen);
    HGDIOBJ ob = SelectObject(dc, br);
    RoundRect(dc, l, t, r, b, 12, 12);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    DeleteObject(pen);
    DeleteObject(br);
    textAt(dc, l + 10, t + 6, title, RGB(0, 90, 82), fontBold);
}

void drawSeries(HDC dc, int which, int left, int top, int right, int bottom, COLORREF col, long maxV) {
    int n = history.size();
    if (n < 2) return;
    HPEN pen = CreatePen(PS_SOLID, 2, col);
    HGDIOBJ op = SelectObject(dc, pen);
    for (int i = 0; i < n; i++) {
        long v = (which == 0) ? history.at(i).waiting : history.at(i).longestWait;
        int x = left + (right - left) * i / (RingBuffer::CAP - 1);
        int y = bottom - (int)((long)(bottom - top) * v / maxV);
        if (i == 0) MoveToEx(dc, x, y, NULL);
        else        LineTo(dc, x, y);
    }
    SelectObject(dc, op);
    DeleteObject(pen);
}

// ===== PART 17B: lively animations (V6): smooth bars + a living hospital floor =====
// Everything is drawn off-screen first (double buffer) and copied once, so nothing flickers.
double dispSev[6] = { 0, 0, 0, 0, 0, 0 };        // bar heights that glide to the real value
double dispDept[NDEPT] = { 0 };

bool stepBars() {                                 // one easing step, returns true while something still moves
    Stats st = computeStats();
    bool moving = false;
    for (int s = 1; s <= 5; s++) {
        double target = st.perSev[s];
        double diff = target - dispSev[s];
        if (fabs(diff) < 0.02) { if (dispSev[s] != target) { dispSev[s] = target; moving = true; } }
        else { dispSev[s] += diff * 0.22; moving = true; }
    }
    for (int d = 0; d < NDEPT; d++) {
        double target = usedBeds(d);
        double diff = target - dispDept[d];
        if (fabs(diff) < 0.02) { if (dispDept[d] != target) { dispDept[d] = target; moving = true; } }
        else { dispDept[d] += diff * 0.22; moving = true; }
    }
    return moving;
}

// ---- layout of the hospital floor (all numbers are pixels inside the strip) ----
const int STRIP_Y = 694, STRIP_H = 150, STRIP_W = 1320;
const int WAIT_L = 6, WAIT_R = 470;               // waiting room
const int ROOM_TOP = 22, ROOM_BOT = 110;          // rooms
const int HALL_Y = 126;                           // feet line of the corridor
const int EXIT_X = 1275;                          // exit door
const int BED_W = 28, BED_STEP = 34, BED_TOP = 62, BED_H = 18;

int roomWidth(int d) { return depts[d].capacity * BED_STEP + 14; }
int roomLeft(int d) {
    int x = 560;
    for (int i = 0; i < d; i++) x += roomWidth(i) + 6;
    return x;
}
int bedLeft(int d, int b) { return roomLeft(d) + 10 + b * BED_STEP; }

bool findBedOf(int id, int& d, int& b) {
    for (int i = 0; i < NDEPT; i++)
        for (int j = 0; j < depts[i].capacity; j++)
            if (depts[i].bedPatient[j] == id) { d = i; b = j; return true; }
    return false;
}

string shortName(const string& s, size_t maxLen) {
    size_t sp = s.find(' ');
    string t = (sp == string::npos) ? s : s.substr(0, sp);
    if (t.size() > maxLen) t = t.substr(0, maxLen);
    return t;
}

// ---- PA announcements (scrolling banner) ----
vector<string> paQueue;
string paCur = "";
int paX = 0;
int paIdle = 0;
void addPA(const string& s) {
    if (paQueue.size() < 6) paQueue.push_back(s);
}

// ---- people walking around ----
struct Pt { double x; double y; };
struct Person {
    int id;
    int state;                      // 0 waiting room, 1 walking to bed, 2 in bed, 3 leaving
    double x, y;
    vector<Pt> path;
    size_t pi;
    double tx, ty;
    int pause;
    bool moving;
    int d, b;
    int sev;
    COLORREF col;
    string name;
};
map<int, Person> people;
double docX[NDEPT] = { -1, -1, -1, -1 };
bool docMoving[NDEPT] = { false, false, false, false };

// V9: the rounds nurse walks from bed to bed, so the hospital floor is never completely still
double nurseX = -1;
bool nurseMoving = false;
int nurseWait = 0;
double nurseTargetX = -1;

double pickNurseTarget() {                        // a bed that has a patient, otherwise the middle of a room
    int total = 0;
    for (int d = 0; d < NDEPT; d++)
        for (int b = 0; b < depts[d].capacity; b++)
            if (depts[d].bedPatient[b] != 0) total++;
    if (total > 0) {
        int pick = rand() % total, k = 0;
        for (int d = 0; d < NDEPT; d++)
            for (int b = 0; b < depts[d].capacity; b++)
                if (depts[d].bedPatient[b] != 0) {
                    if (k == pick) return (double)(bedLeft(d, b) + BED_W / 2);
                    k++;
                }
    }
    int d = rand() % NDEPT;
    return (double)(roomLeft(d) + roomWidth(d) / 2);
}

void pickWanderTarget(Person& q) {
    q.tx = WAIT_L + 24 + rand() % (WAIT_R - WAIT_L - 56);
    q.ty = 84 + rand() % 22;
}

bool follow(Person& q, double speed) {              // walk along the path, true when finished
    q.moving = false;
    if (q.pi >= q.path.size()) return true;
    double dx = q.path[q.pi].x - q.x, dy = q.path[q.pi].y - q.y;
    double dist = sqrt(dx * dx + dy * dy);
    if (dist <= speed) { q.x = q.path[q.pi].x; q.y = q.path[q.pi].y; q.pi++; return q.pi >= q.path.size(); }
    q.x += dx / dist * speed;
    q.y += dy / dist * speed;
    q.moving = true;
    return false;
}

void buildToBed(Person& q, int d, int b) {
    double cx = bedLeft(d, b) + BED_W / 2;
    q.path.clear();
    Pt p1 = { q.x, (double)HALL_Y }; q.path.push_back(p1);
    Pt p2 = { cx, (double)HALL_Y };  q.path.push_back(p2);
    Pt p3 = { cx, 102.0 };           q.path.push_back(p3);
    q.pi = 0;
    q.d = d; q.b = b;
}

void stepStrip() {                                // called every 40 ms: updates every figure
    // 1) sync the figures with the real data (patients, beds)
    for (Node* n = records.first(); n; n = n->next) {
        const Patient& p = n->data;
        map<int, Person>::iterator it = people.find(p.id);
        int d = 0, b = 0;
        bool inBed = findBedOf(p.id, d, b);
        if (!p.treated) {
            if (it == people.end()) {
                Person q;
                q.id = p.id; q.state = 0; q.x = WAIT_L + 6; q.y = HALL_Y; q.pi = 0;
                q.pause = 0; q.moving = false; q.d = 0; q.b = 0;
                q.sev = p.severity; q.col = severityColor(p.severity); q.name = shortName(p.name, 8);
                pickWanderTarget(q);
                people[p.id] = q;
                addPA("Reception: new patient " + shortName(p.name, 12) + " (" + severityName(p.severity) + ")");
                if (p.severity == 1) addPA("CODE RED - critical patient " + shortName(p.name, 12) + ", ICU team to reception!");
            }
            else {
                Person& q = it->second;
                if (q.state != 0) {                           // Undo: back to the waiting room
                    q.state = 0; q.x = WAIT_L + 6; q.y = HALL_Y; q.path.clear(); q.pi = 0; pickWanderTarget(q);
                }
                q.sev = p.severity; q.col = severityColor(p.severity);
            }
        }
        else if (it != people.end()) {
            Person& q = it->second;
            if (inBed) {
                if (q.state == 0 || (q.state == 1 && (q.d != d || q.b != b))) {
                    buildToBed(q, d, b);
                    if (q.state == 0) addPA(shortName(p.name, 12) + ", please go to " + string(depts[d].name) + " bed " + to_string(b + 1));
                    q.state = 1;
                }
            }
            else if (q.state == 1 || q.state == 2) {         // treatment over: walk out
                double cx = bedLeft(q.d, q.b) + BED_W / 2;
                q.x = cx; q.y = 102; q.path.clear(); q.pi = 0;
                Pt a = { cx, (double)HALL_Y };     q.path.push_back(a);
                Pt c = { (double)EXIT_X, (double)HALL_Y }; q.path.push_back(c);
                q.state = 3;
                addPA(shortName(p.name, 12) + " has been discharged. Get well soon!");
            }
            else if (q.state == 0) {
                people.erase(it);
            }
        }
    }
    for (map<int, Person>::iterator it = people.begin(); it != people.end(); ) {   // patients removed / cleared
        if (it->second.state != 3 && records.find(it->first) == NULL) people.erase(it++);
        else ++it;
    }
    // 2) move everybody
    for (map<int, Person>::iterator it = people.begin(); it != people.end(); ) {
        Person& q = it->second;
        if (q.state == 0) {
            q.moving = false;
            if (q.pause > 0) q.pause--;
            else {
                double dx = q.tx - q.x, dy = q.ty - q.y;
                double dist = sqrt(dx * dx + dy * dy);
                if (dist < 2.0) { q.pause = 25 + rand() % 70; pickWanderTarget(q); }
                else { q.x += dx / dist * 1.4; q.y += dy / dist * 1.4; q.moving = true; }
            }
            ++it;
        }
        else if (q.state == 1) {
            if (follow(q, 4.5)) q.state = 2;
            ++it;
        }
        else if (q.state == 3) {
            if (follow(q, 4.0)) people.erase(it++);
            else ++it;
        }
        else { q.moving = false; ++it; }
    }
    // 3) doctors visit the occupied beds of their room
    for (int d = 0; d < NDEPT; d++) {
        int occ[MAXBEDS]; int cnt = 0;
        for (int b = 0; b < depts[d].capacity; b++) if (depts[d].bedPatient[b] != 0) occ[cnt++] = b;
        double target = roomLeft(d) + roomWidth(d) * 0.5 + 26.0 * sin(animTick * 0.008 + d * 1.7);
        if (cnt > 0) target = bedLeft(d, occ[(animTick / 100 + d) % cnt]) + 8;   // V9: drift when the room is empty
        if (docX[d] < 0) docX[d] = target;
        double diff = target - docX[d];
        docMoving[d] = fabs(diff) > 1.0;
        if (diff > 1.6) docX[d] += 1.6; else if (diff < -1.6) docX[d] -= 1.6; else docX[d] = target;
    }
    // 3b) V9: the rounds nurse walks from bed to bed, waits a moment, then goes to the next one
    if (nurseX < 0) { nurseX = roomLeft(0) + 30; nurseTargetX = pickNurseTarget(); }
    if (nurseWait > 0) {
        nurseWait--;
        nurseMoving = false;
    }
    else {
        if (nurseTargetX < 0) nurseTargetX = pickNurseTarget();
        double ndiff = nurseTargetX - nurseX;
        nurseMoving = fabs(ndiff) > 1.0;
        if (ndiff > 1.5) nurseX += 1.5;
        else if (ndiff < -1.5) nurseX -= 1.5;
        else { nurseX = nurseTargetX; nurseTargetX = -1; nurseWait = 40 + rand() % 80; }
    }
    // 4) PA banner
    paX -= 3;
    if (paCur.empty() || paX < -(int)(paCur.size() * 8)) {
        if (!paQueue.empty()) { paCur = paQueue[0]; paQueue.erase(paQueue.begin()); }
        else if (criticalWaiting > 0) paCur = "NURSE CALL - a critical patient is waiting at reception!";
        else {
            const char* idle[6] = {
                "Welcome. Severity 1 patients are always seen first.",
                "Please keep the hallways clear.",
                "Doctors to your rooms please. Beds free up after treatment.",
                "Hand hygiene saves lives. Please sanitize your hands.",
                "Waiting patients become more urgent the longer they wait.",
                "Quiet please, patients are resting." };
            paCur = idle[paIdle % 6];
            paIdle++;
        }
        paX = 690;
    }
}

// ---- small drawing helpers ----
void shapeRound(HDC dc, int l, int t, int r, int b, int rad, COLORREF fill, COLORREF border) {
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HBRUSH br = CreateSolidBrush(fill);
    HGDIOBJ op = SelectObject(dc, pen);
    HGDIOBJ ob = SelectObject(dc, br);
    RoundRect(dc, l, t, r, b, rad, rad);
    SelectObject(dc, op); SelectObject(dc, ob);
    DeleteObject(pen); DeleteObject(br);
}

void shapeCircle(HDC dc, int l, int t, int r, int b, COLORREF fill, COLORREF border) {
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HBRUSH br = CreateSolidBrush(fill);
    HGDIOBJ op = SelectObject(dc, pen);
    HGDIOBJ ob = SelectObject(dc, br);
    Ellipse(dc, l, t, r, b);
    SelectObject(dc, op); SelectObject(dc, ob);
    DeleteObject(pen); DeleteObject(br);
}

void lineAt(HDC dc, int x1, int y1, int x2, int y2, int w, COLORREF c) {
    HPEN pen = CreatePen(PS_SOLID, w, c);
    HGDIOBJ op = SelectObject(dc, pen);
    MoveToEx(dc, x1, y1, NULL);
    LineTo(dc, x2, y2);
    SelectObject(dc, op);
    DeleteObject(pen);
}

HFONT fontSmall = NULL;
void textCenter(HDC dc, int cx, int y, const string& s, COLORREF c, HFONT f) {
    SetTextColor(dc, c);
    HGDIOBJ o = SelectObject(dc, f);
    SIZE sz;
    GetTextExtentPoint32A(dc, s.c_str(), (int)s.size(), &sz);
    TextOutA(dc, cx - sz.cx / 2, y, s.c_str(), (int)s.size());
    SelectObject(dc, o);
}

// kind: 0 patient, 1 doctor (white coat + cross), 2 nurse (pink + cap). phase < 0 means standing still
// look (V9): shifts the head a pixel or two left/right, so a standing figure can glance around
void drawFigure(HDC dc, int cx, int feet, COLORREF col, int kind, double phase, int look = 0) {
    COLORREF dark = blend(col, RGB(0, 0, 0), 35);
    int swing = (phase < 0) ? 0 : (int)(4.0 * sin(phase));
    lineAt(dc, cx - 3, feet - 6, cx - 3 + swing, feet, 2, RGB(60, 70, 90));
    lineAt(dc, cx + 3, feet - 6, cx + 3 - swing, feet, 2, RGB(60, 70, 90));
    shapeRound(dc, cx - 7, feet - 20, cx + 8, feet - 5, 7, col, dark);
    shapeCircle(dc, cx - 5 + look, feet - 32, cx + 6 + look, feet - 21, RGB(255, 224, 190), dark);
    if (kind == 1) {
        fillBox(dc, cx - 1, feet - 17, cx + 2, feet - 9, RGB(214, 40, 57));
        fillBox(dc, cx - 3, feet - 14, cx + 4, feet - 12, RGB(214, 40, 57));
        lineAt(dc, cx - 4, feet - 19, cx - 4, feet - 12, 1, RGB(60, 70, 90));      // stethoscope
        fillBox(dc, cx - 5 + look, feet - 33, cx + 7 + look, feet - 30, RGB(40, 70, 110));   // hair
    }
    else if (kind == 2) {
        fillBox(dc, cx - 5 + look, feet - 35, cx + 7 + look, feet - 31, RGB(255, 255, 255)); // cap
        fillBox(dc, cx + look, feet - 36, cx + 2 + look, feet - 33, RGB(214, 40, 57));
    }
}

void drawAmbulance(HDC dc, int x, int y, bool siren) {
    shapeRound(dc, x, y, x + 34, y + 14, 4, RGB(255, 255, 255), RGB(90, 90, 90));
    shapeRound(dc, x + 34, y + 4, x + 46, y + 14, 4, RGB(240, 240, 240), RGB(90, 90, 90));
    fillBox(dc, x + 38, y + 6, x + 44, y + 9, RGB(150, 200, 235));
    fillBox(dc, x + 14, y + 3, x + 18, y + 11, RGB(214, 40, 57));
    fillBox(dc, x + 11, y + 6, x + 21, y + 8, RGB(214, 40, 57));
    COLORREF lamp = RGB(120, 120, 120);
    if (siren) lamp = ((animTick / 3) % 2 == 0) ? RGB(255, 40, 40) : RGB(40, 90, 255);
    fillBox(dc, x + 28, y - 3, x + 33, y, lamp);
    shapeCircle(dc, x + 5, y + 10, x + 13, y + 18, RGB(40, 40, 40), RGB(40, 40, 40));
    shapeCircle(dc, x + 34, y + 10, x + 42, y + 18, RGB(40, 40, 40), RGB(40, 40, 40));
}

void drawStrip(HDC dc) {                          // the living hospital floor
    if (!fontSmall) fontSmall = CreateFontA(-11, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, STRIP_W, STRIP_H);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    fillBox(mem, 0, 0, STRIP_W, STRIP_H, bgColor);
    SetBkMode(mem, TRANSPARENT);
    drawCard(mem, 0, 0, STRIP_W - 4, STRIP_H - 2, "");

    // ---- title bar: clock, PA banner, nurse call lamp ----
    time_t nowT = time(NULL);
    struct tm* lt = localtime(&nowT);
    char clk[32] = "--:--:--";
    if (lt) strftime(clk, sizeof(clk), "%H:%M:%S", lt);
    shapeRound(mem, 8, 3, 100, 21, 6, RGB(30, 40, 48), RGB(30, 40, 48));
    textAt(mem, 18, 4, clk, RGB(120, 255, 170), fontBold);
    textAt(mem, 110, 4, "HOSPITAL FLOOR (live)", RGB(0, 90, 82), fontBold);
    // PA banner: amber LED text scrolling right to left inside a dark box
    int bl = 300, br = 990;
    shapeRound(mem, bl, 3, br, 21, 6, RGB(28, 28, 32), RGB(70, 70, 76));
    textAt(mem, bl + 8, 4, "PA:", RGB(255, 120, 60), fontBold);
    HRGN clip = CreateRectRgn(bl + 40, 4, br - 4, 20);
    SelectClipRgn(mem, clip);
    textAt(mem, bl + 40 + paX, 4, paCur, RGB(255, 190, 50), fontBold);
    SelectClipRgn(mem, NULL);
    DeleteObject(clip);
    bool alarm = (criticalWaiting > 0);
    {
        int pp = pulsePct();
        COLORREF lampc = alarm ? blend(RGB(214, 40, 57), RGB(255, 140, 140), pp) : RGB(76, 175, 80);
        shapeCircle(mem, 1010, 4, 1026, 20, lampc, RGB(60, 60, 60));
        textAt(mem, 1034, 4, alarm ? "NURSE CALL!" : "All calm", alarm ? RGB(214, 40, 57) : RGB(40, 120, 50), fontBold);
        int tot = 0, cap = 0;
        for (int d = 0; d < NDEPT; d++) { tot += usedBeds(d); cap += depts[d].capacity; }
        textAt(mem, 1150, 4, "Beds " + to_string(tot) + "/" + to_string(cap), RGB(0, 90, 82), fontBold);
    }

    // ---- floors ----
    shapeRound(mem, WAIT_L, ROOM_TOP, WAIT_R, ROOM_BOT, 8, RGB(255, 251, 230), RGB(205, 190, 140));     // waiting room
    for (int x = WAIT_L + 40; x < WAIT_R; x += 40) lineAt(mem, x, ROOM_TOP + 14, x, ROOM_BOT - 2, 1, RGB(246, 238, 205));
    fillBox(mem, WAIT_L + 8, ROOM_TOP + 3, WAIT_R - 8, ROOM_TOP + 15, RGB(245, 190, 70));
    int waiting = 0;
    for (Node* n = records.first(); n; n = n->next) if (!n->data.treated) waiting++;
    textCenter(mem, (WAIT_L + WAIT_R) / 2, ROOM_TOP + 3, "WAITING ROOM  (" + to_string(waiting) + ")", RGB(90, 50, 0), fontSmall);
    for (int x = WAIT_L + 16; x < WAIT_R - 30; x += 46)                                                  // chairs on the wall
        shapeRound(mem, x, ROOM_TOP + 20, x + 28, ROOM_TOP + 32, 5, RGB(160, 170, 180), RGB(110, 120, 130));

    shapeRound(mem, 478, ROOM_TOP, 552, ROOM_BOT, 8, RGB(238, 242, 255), RGB(150, 160, 205));           // reception / triage
    fillBox(mem, 484, ROOM_TOP + 3, 546, ROOM_TOP + 15, RGB(92, 107, 192));
    textCenter(mem, 515, ROOM_TOP + 3, "TRIAGE", RGB(255, 255, 255), fontSmall);

    COLORREF roomFill[4] = { RGB(255, 235, 238), RGB(255, 243, 224), RGB(232, 245, 233), RGB(227, 242, 253) };
    COLORREF signCol[4] = { RGB(214, 40, 57), RGB(247, 127, 0), RGB(56, 142, 60), RGB(30, 110, 190) };
    for (int d = 0; d < NDEPT; d++) {
        int l = roomLeft(d), r = l + roomWidth(d);
        shapeRound(mem, l, ROOM_TOP, r, ROOM_BOT, 8, roomFill[d % 4], blend(signCol[d % 4], RGB(255, 255, 255), 40));
        fillBox(mem, l + 6, ROOM_TOP + 3, r - 6, ROOM_TOP + 15, signCol[d % 4]);
        int used = usedBeds(d);
        textCenter(mem, (l + r) / 2, ROOM_TOP + 3, string(depts[d].name) + "  " + to_string(used) + "/" + to_string(depts[d].capacity),
            RGB(255, 255, 255), fontSmall);
    }
    // corridor
    fillBox(mem, 6, 112, STRIP_W - 12, 140, RGB(236, 239, 241));
    for (int x = 6 + 30; x < STRIP_W - 12; x += 60) lineAt(mem, x, 112, x, 140, 1, RGB(222, 226, 229));
    // road with ambulance (behind the people)
    fillBox(mem, 6, 140, STRIP_W - 12, 148, RGB(95, 100, 108));
    for (int x = -((animTick * 4) % 40); x < STRIP_W - 40; x += 40)
        if (x > 6) fillBox(mem, x, 143, x + 20 > STRIP_W - 12 ? STRIP_W - 12 : x + 20, 145, RGB(240, 240, 240));
    int ax = (animTick * (alarm ? 9 : 5)) % (STRIP_W + 200) - 140;
    if (ax > 0 && ax < STRIP_W - 80) drawAmbulance(mem, ax, 126, alarm);
    // exit door
    shapeRound(mem, EXIT_X - 28, 96, EXIT_X + 28, 140, 6, RGB(200, 235, 205), RGB(76, 175, 80));
    fillBox(mem, EXIT_X - 20, 98, EXIT_X + 20, 110, RGB(56, 142, 60));
    textCenter(mem, EXIT_X, 98, "EXIT", RGB(255, 255, 255), fontSmall);

    // ---- triage nurse behind her desk ----
    {
        int nx = 515 + (int)(16.0 * sin(animTick * 0.045));
        bool mv = fabs(cos(animTick * 0.045)) > 0.15;
        drawFigure(mem, nx, 100, RGB(255, 170, 200), 2, mv ? animTick * 0.35 : -1.0);
        shapeRound(mem, 486, 92, 544, 108, 5, RGB(160, 120, 80), RGB(110, 80, 50));
    }

    // ---- beds, doctors ----
    time_t now = time(NULL);
    for (int d = 0; d < NDEPT; d++) {
        for (int b = 0; b < depts[d].capacity; b++) {
            int x = bedLeft(d, b);
            int id = depts[d].bedPatient[b];
            bool arriving = false;
            string nm = "";
            COLORREF col = RGB(150, 150, 150);
            if (id != 0) {
                map<int, Person>::iterator it = people.find(id);
                if (it != people.end()) { arriving = (it->second.state == 1); nm = it->second.name; col = it->second.col; }
                else {
                    Node* n = records.find(id);
                    if (n) { nm = shortName(n->data.name, 8); col = severityColor(n->data.severity); }
                }
            }
            if (id != 0 && !arriving) {
                int pp = pulsePct();
                int grow = pp / 34;                           // the bed pulses while occupied
                shapeRound(mem, x - grow, BED_TOP - grow, x + BED_W + grow, BED_TOP + BED_H + grow, 6,
                    blend(col, RGB(255, 255, 255), 55 - pp / 3), blend(col, RGB(0, 0, 0), 30));
                shapeCircle(mem, x + 3, BED_TOP + 3, x + 14, BED_TOP + 14, RGB(255, 224, 190), blend(col, RGB(0, 0, 0), 40));
                fillBox(mem, x + 15, BED_TOP + 4, x + BED_W - 2, BED_TOP + BED_H - 3, RGB(255, 255, 255));   // blanket
                textCenter(mem, x + BED_W / 2, BED_TOP - 14, shortName(nm, 5), RGB(40, 40, 40), fontSmall);
                long el = (long)(now - depts[d].bedStart[b]);
                if (el < 0) el = 0;
                if (el > TREAT_SECONDS) el = TREAT_SECONDS;
                fillBox(mem, x, BED_TOP + BED_H + 3, x + BED_W, BED_TOP + BED_H + 6, RGB(215, 225, 223));
                fillBox(mem, x, BED_TOP + BED_H + 3, x + BED_W * (TREAT_SECONDS - (int)el) / TREAT_SECONDS, BED_TOP + BED_H + 6, col);
            }
            else {
                shapeRound(mem, x, BED_TOP, x + BED_W, BED_TOP + BED_H, 6, RGB(250, 252, 252), RGB(170, 195, 190));
                fillBox(mem, x + 3, BED_TOP + 3, x + 11, BED_TOP + BED_H - 3, RGB(228, 238, 236));            // empty pillow
            }
        }
        if (docX[d] >= 0)
            drawFigure(mem, (int)docX[d], 108, RGB(255, 255, 255), 1, docMoving[d] ? animTick * 0.35 : -1.0);
    }
    if (nurseX >= 0)                                          // V9: the rounds nurse
        drawFigure(mem, (int)nurseX, 108, RGB(255, 170, 200), 2, nurseMoving ? animTick * 0.35 : -1.0);

    // ---- patients: waiting room, walking, leaving ----
    for (int pass = 0; pass < 2; pass++) {                      // pass 0 = normal, pass 1 = critical on top
        for (map<int, Person>::iterator it = people.begin(); it != people.end(); ++it) {
            const Person& q = it->second;
            if (q.state == 2) continue;
            if ((q.sev == 1 && q.state == 0) != (pass == 1)) continue;
            int cx = (int)q.x, feet = (int)q.y;
            double phase = q.moving ? (q.x + q.y) * 0.4 : -1.0;
            if (q.state == 0 && q.sev == 1) {                    // critical: bounces, red alert badge
                feet -= (int)(6.0 * fabs(sin(animTick * 0.35 + q.id)));
            }
            else if (q.state == 0 && !q.moving) {
                feet -= (int)(1.0 * (1.0 + sin(animTick * 0.15 + q.id)));   // breathing
            }
            drawFigure(mem, cx, feet, q.col, 0, phase);
            if (q.state == 0 && q.sev == 1) {
                int pp = pulsePct();
                COLORREF badge = blend(RGB(214, 40, 57), RGB(255, 190, 40), pp);
                int rr = 7 + pp / 40;
                shapeCircle(mem, cx + 14 - rr, feet - 28 - rr, cx + 14 + rr, feet - 28 + rr, badge, RGB(120, 0, 10));
                textAt(mem, cx + 11, feet - 36, "!", RGB(255, 255, 255), fontBold);
            }
            textCenter(mem, cx, feet - 46, q.name, (q.sev == 1) ? RGB(190, 20, 40) : RGB(40, 40, 40), fontSmall);
        }
    }

    BitBlt(dc, 0, STRIP_Y, STRIP_W, STRIP_H, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

void drawDashboard(HDC dc) {                            // double-buffered: draw off-screen, then copy
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, DASH_W, DASH_H);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    fillBox(mem, 0, 0, DASH_W, DASH_H, bgColor);
    SetBkMode(mem, TRANSPARENT);
    Stats st = computeStats();
    int W = DASH_W - 4;

    // ---- chart 1: bars = waiting patients per severity ----
    drawCard(mem, 0, 0, W, 148, "Waiting patients by severity");
    int maxC = 5;
    for (int s = 1; s <= 5; s++) if (st.perSev[s] > maxC) maxC = st.perSev[s];
    int base = 126, top = 44;
    for (int s = 1; s <= 5; s++) {
        int x = 22 + (s - 1) * 58;
        int h = (int)((base - top) * dispSev[s] / maxC);
        fillBox(mem, x, base - h, x + 42, base, severityColor(s));
        textAt(mem, x + 14, base - h - 18, to_string(st.perSev[s]), RGB(40, 40, 40), fontBold);
        textAt(mem, x + 16, base + 2, to_string(s), RGB(90, 90, 90), fontUI);
    }
    fillBox(mem, 14, base, W - 14, base + 1, RGB(150, 150, 150));

    // ---- chart 2: bars = beds used in each department ----
    drawCard(mem, 0, 154, W, 274, "Beds used per department");
    for (int d = 0; d < NDEPT; d++) {
        int y = 184 + d * 21;
        int used = usedBeds(d), cap = depts[d].capacity;
        textAt(mem, 10, y, depts[d].name, RGB(40, 40, 40), fontUI);
        fillBox(mem, 74, y + 1, 244, y + 17, RGB(228, 238, 236));
        COLORREF c = (used == cap) ? RGB(214, 40, 57) : (used * 100 / cap >= 60) ? RGB(247, 127, 0) : RGB(76, 175, 80);
        fillBox(mem, 74, y + 1, 74 + (int)(170.0 * dispDept[d] / cap), y + 17, c);
        textAt(mem, 254, y, to_string(used) + "/" + to_string(cap) + (used == cap ? " FULL" : ""), c, fontBold);
    }

    // ---- chart 3: lines = last 2 minutes (ring buffer) ----
    drawCard(mem, 0, 280, W, 462, "Last 2 minutes (every 2 s)");
    int L = 34, R = W - 14, T = 310, B = 410;
    fillBox(mem, L, B, R, B + 1, RGB(150, 150, 150));
    fillBox(mem, L, T, L + 1, B, RGB(150, 150, 150));
    fillBox(mem, L, (T + B) / 2, R, (T + B) / 2 + 1, RGB(225, 225, 225));
    long maxW = 5, maxL = 30;
    for (int i = 0; i < history.size(); i++) {
        if (history.at(i).waiting > maxW) maxW = history.at(i).waiting;
        if (history.at(i).longestWait > maxL) maxL = history.at(i).longestWait;
    }
    if (history.size() < 2) textAt(mem, L + 10, (T + B) / 2 - 8, "collecting data...", RGB(120, 120, 120), fontUI);
    drawSeries(mem, 0, L, T, R, B, RGB(0, 150, 136), maxW);
    drawSeries(mem, 1, L, T, R, B, RGB(247, 127, 0), maxL);
    textAt(mem, 10, 416, "Waiting patients: " + to_string(st.waiting) + "  (top = " + to_string(maxW) + ")", RGB(0, 150, 136), fontUI);
    textAt(mem, 10, 436, "Longest wait: " + mmss(st.maxWait) + "  (top = " + mmss(maxL) + ")", RGB(210, 100, 0), fontUI);

    BitBlt(dc, DASH_X, DASH_Y, DASH_W, DASH_H, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

// ===== PART 17C: simulation and reset =====
void onSimToggle() {
    simOn = !simOn;
    SetWindowTextA(hSimBtn, simOn ? "Simulation: ON" : "Simulation: OFF");
    if (simOn) {
        for (int i = 0; i < 6; i++) addRandomPatient();     // quick start: 6 random patients now
        simAddCounter = 0; simTreatCounter = 0;
        statusOk("Simulation started: random patients arrive and are treated automatically.");
    }
    else {
        statusInfo("Simulation stopped.");
    }
}

void onClearAll(HWND hwnd) {
    if (MessageBoxA(hwnd, "Delete ALL patients from the queue and start fresh?\n\n"
        "The permanent registry (IDs and medical histories) is KEPT, "
        "so a returning patient still gets his old ID and his old history.\n\n"
        "The morgue is cleared as well (the medical histories are kept).",
        "Clear all", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
    simOn = false;
    SetWindowTextA(hSimBtn, "Simulation: OFF");
    records.clear();
    while (!treatStack.empty()) treatStack.pop();
    resetBeds();
    history.clear();
    nextId = 1;
    arrivalCounter = 0;
    ambulanceX = -1000;
    newPatientId = 0; newFlashTicks = 0;
    clearInputs(hwnd);
    morgue.clear();                                     // V8: the morgue goes with the queue
    morgueSave();
    updateMorgueButton();
    if (hMorgue) InvalidateRect(hMorgue, NULL, TRUE);
    afterChange();
    statusOk("Everything was cleared (the morgue too). Ready for new patients.");
}

// ===== PART 17D: V5 - city map (Graph + Dijkstra) and vitals triage score =====
// This part opens a second window ("Map + Vitals") from the button in the main window.
//
// (1) GRAPH: the city is a graph. Nodes = places, road junctions and hospitals.
//     Edges = roads, the weight = driving minutes. It is stored as an ADJACENCY LIST:
//     adj[u] is a vector with all roads that leave node u.
// (2) DIJKSTRA: finds the shortest driving time from the accident place to every node,
//     using a priority_queue (min-heap). Complexity O((V + E) log V).
//     The nearest hospital that still has a free bed gets the ambulance.
// (3) PATH: prevNode[] remembers where we came from. A STACK rebuilds the path
//     from the hospital back to the accident place (it comes out in the right order).
// (4) VITALS SCORE: pulse, blood pressure, temperature and oxygen give points
//     (inspired by the NEWS early warning score, simplified, for learning only).
//     Total points -> severity 1..5. The user can still change the final severity.

const int NNODE = 13;                       // nodes 0-5 places, 6-8 junctions, 9-12 hospitals
const int NPLACE = 6;
const int NHOSP = 4;
const int FIRST_HOSP = 9;
const int INF_DIST = 1000000;
const int HOSP_BED_SECONDS = 40;            // an ambulance patient keeps a hospital bed this long

struct MapNode { const char* name; int x; int y; };
const MapNode mapNodes[NNODE] = {
    { "Shubra",      50,  60 },    // 0
    { "Downtown",   250, 190 },    // 1
    { "Maadi",      330, 340 },    // 2
    { "Nasr City",  560,  70 },    // 3
    { "Giza",        60, 320 },    // 4
    { "Heliopolis", 600, 250 },    // 5
    { "J1",         190,  80 },    // 6
    { "J2",         370, 190 },    // 7
    { "J3",         200, 330 },    // 8
    { "Nile Hosp.", 330,  50 },    // 9
    { "Central H.", 480, 190 },    // 10
    { "City Hosp.", 110, 190 },    // 11
    { "Delta Hosp.", 480, 350 }    // 12
};

struct Edge { int to; int w; };             // one road: where it goes and how many minutes
vector<Edge> adj[NNODE];                    // the Graph (adjacency list)
bool mapBuilt = false;

void addRoad(int a, int b, int w) {         // roads work in both directions
    Edge e1; e1.to = b; e1.w = w; adj[a].push_back(e1);
    Edge e2; e2.to = a; e2.w = w; adj[b].push_back(e2);
}

void buildMap() {
    if (mapBuilt) return;
    mapBuilt = true;
    addRoad(0, 6, 4);   addRoad(6, 9, 5);   addRoad(6, 1, 6);   addRoad(0, 11, 5);
    addRoad(11, 1, 4);  addRoad(11, 4, 6);  addRoad(4, 8, 5);   addRoad(8, 1, 5);
    addRoad(8, 2, 4);   addRoad(1, 7, 5);   addRoad(7, 9, 6);   addRoad(7, 10, 4);
    addRoad(7, 2, 6);   addRoad(2, 12, 5);  addRoad(12, 10, 5); addRoad(10, 3, 5);
    addRoad(3, 9, 7);   addRoad(10, 5, 4);  addRoad(5, 12, 6);  addRoad(3, 5, 5);
}

// ---- Dijkstra ----
int distTo[NNODE];                          // shortest known time from the start
int prevNode[NNODE];                        // the node we came from (to rebuild the path)
bool settledNode[NNODE];
vector<string> dijkstraLog;                 // steps shown in the list at the bottom right
bool dijkstraDone = false;

void dijkstra(int src) {
    for (int i = 0; i < NNODE; i++) { distTo[i] = INF_DIST; prevNode[i] = -1; settledNode[i] = false; }
    dijkstraLog.clear();
    typedef pair<int, int> PII;             // (distance, node)
    priority_queue<PII, vector<PII>, greater<PII> > pq;   // min-heap: smallest distance on top
    distTo[src] = 0;
    pq.push(PII(0, src));
    int step = 0;
    while (!pq.empty()) {
        PII top = pq.top(); pq.pop();
        int d = top.first, u = top.second;
        if (settledNode[u]) continue;       // old entry, a shorter way was already found
        settledNode[u] = true;
        step++;
        string line = "Step " + to_string(step) + ": take " + mapNodes[u].name + "  (" + to_string(d) + " min)";
        if (prevNode[u] >= 0) line += "  from " + string(mapNodes[prevNode[u]].name);
        dijkstraLog.push_back(line);
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            int nd = d + adj[u][k].w;
            if (!settledNode[v] && nd < distTo[v]) {   // found a shorter way to v
                distTo[v] = nd;
                prevNode[v] = u;
                pq.push(PII(nd, v));
            }
        }
    }
    dijkstraDone = true;
}

vector<int> buildPath(int target) {         // Stack: push from target back to start, pop gives start -> target
    stack<int> st;
    for (int v = target; v != -1; v = prevNode[v]) st.push(v);
    vector<int> path;
    while (!st.empty()) { path.push_back(st.top()); st.pop(); }
    return path;
}

// ---- hospitals and free beds ----
struct Hospital {
    int node;                               // which map node
    int capacity;
    int freeBeds;
    vector<time_t> releases;                // when each reserved bed becomes free again
};

Hospital hosp[NHOSP];

void resetHospitals() {
    const int caps[NHOSP] = { 3, 2, 3, 4 };
    const int frees[NHOSP] = { 2, 0, 1, 3 };    // Central starts FULL so the demo shows the skip
    for (int h = 0; h < NHOSP; h++) {
        hosp[h].node = FIRST_HOSP + h;
        hosp[h].capacity = caps[h];
        hosp[h].freeBeds = frees[h];
        hosp[h].releases.clear();
    }
}

int hospitalIndexOfNode(int node) { return node - FIRST_HOSP; }

// ---- vitals score ----
struct Vitals { int pulse; int sbp; double temp; int spo2; };
struct Triage { int pPulse; int pBp; int pTemp; int pSpo2; int total; int severity; bool redFlag; };

int pointsPulse(int v) {
    if (v <= 40) return 3;
    if (v <= 50) return 1;
    if (v <= 90) return 0;
    if (v <= 110) return 1;
    if (v <= 130) return 2;
    return 3;
}
int pointsBp(int v) {                       // systolic blood pressure
    if (v <= 90) return 3;
    if (v <= 100) return 2;
    if (v <= 110) return 1;
    if (v <= 219) return 0;
    return 3;
}
int pointsTemp(double v) {
    if (v <= 35.0) return 3;
    if (v <= 36.0) return 1;
    if (v <= 38.0) return 0;
    if (v <= 39.0) return 1;
    return 2;
}
int pointsSpo2(int v) {                     // oxygen saturation
    if (v <= 91) return 3;
    if (v <= 93) return 2;
    if (v <= 95) return 1;
    return 0;
}

Triage computeTriage(const Vitals& v) {
    Triage t;
    t.pPulse = pointsPulse(v.pulse);
    t.pBp = pointsBp(v.sbp);
    t.pTemp = pointsTemp(v.temp);
    t.pSpo2 = pointsSpo2(v.spo2);
    t.total = t.pPulse + t.pBp + t.pTemp + t.pSpo2;
    if (t.total >= 9) t.severity = 1;
    else if (t.total >= 7) t.severity = 2;
    else if (t.total >= 5) t.severity = 3;
    else if (t.total >= 3) t.severity = 4;
    else t.severity = 5;
    t.redFlag = (t.pPulse == 3 || t.pBp == 3 || t.pTemp == 3 || t.pSpo2 == 3);
    if (t.redFlag && t.severity > 2) t.severity = 2;       // one extreme value is never "minor"
    return t;
}

// ---- map window state ----
const int MAP_CW = 1120, MAP_CH = 660;      // client size of the map window
const int MAPX = 450, MAPY = 52;            // where the map starts inside the window
enum {
    ID_M_NAME = 301, ID_M_AGE, ID_M_PULSE, ID_M_BP, ID_M_TEMP, ID_M_SPO2,
    ID_M_CALC, ID_M_ADD, ID_M_FINAL, ID_M_PLACE, ID_M_GO, ID_M_RESET, ID_M_LOG
};
HWND hMap = NULL, hmName, hmAge, hmPulse, hmBp, hmTemp, hmSpo2, hmFinal, hmPlace, hmLog;
bool haveCalc = false;
Triage curTri;
int curPlace = 0;                           // accident place used by the last dispatch
string mapMsg[3];                           // messages painted under the buttons

// ambulance animation
bool ambActive = false;
vector<int> routePath;
int routeSeg = 0;
double routeT = 0.0;
double ambPx = 0, ambPy = 0;
int destHospital = -1;
int mapTick = 0;

void setMapMsg(const string& a, const string& b = "", const string& c = "") {
    mapMsg[0] = a; mapMsg[1] = b; mapMsg[2] = c;
}

// Dijkstra from the accident place, pick the nearest hospital with a free bed, start the animation.
bool dispatchAmbulance(int place, int sev) {
    dijkstra(place);
    curPlace = place;
    int nearestAny = -1, best = -1;
    for (int h = 0; h < NHOSP; h++) {
        int dd = distTo[hosp[h].node];
        if (dd >= INF_DIST) continue;
        if (nearestAny < 0 || dd < distTo[hosp[nearestAny].node]) nearestAny = h;
        if (hosp[h].freeBeds > 0 && (best < 0 || dd < distTo[hosp[best].node])) best = h;
    }
    if (best < 0) {
        ambActive = false; routePath.clear(); destHospital = -1;
        setMapMsg("All hospitals are FULL.", "The patient waits until a bed is free.", "");
        playSound(5);
        return false;
    }
    hosp[best].freeBeds--;                                   // reserve the bed
    hosp[best].releases.push_back(time(NULL) + HOSP_BED_SECONDS);
    destHospital = best;
    routePath = buildPath(hosp[best].node);
    routeSeg = 0; routeT = 0.0; ambActive = true;
    ambPx = mapNodes[routePath[0]].x; ambPy = mapNodes[routePath[0]].y;

    string route;
    for (size_t i = 0; i < routePath.size(); i++) {
        if (i) route += " > ";
        route += mapNodes[routePath[i]].name;
    }
    string l1 = string("Accident: ") + mapNodes[place].name + "  (severity " + to_string(sev) + ")";
    string l2 = string("Hospital: ") + mapNodes[hosp[best].node].name + "  - " + to_string(distTo[hosp[best].node]) + " min";
    if (nearestAny != best)
        l2 += string("   (nearest was ") + mapNodes[hosp[nearestAny].node].name + ", but it is FULL)";
    setMapMsg(l1, l2, "Route: " + route);

    SendMessageA(hmLog, LB_RESETCONTENT, 0, 0);
    for (size_t i = 0; i < dijkstraLog.size(); i++)
        SendMessageA(hmLog, LB_ADDSTRING, 0, (LPARAM)dijkstraLog[i].c_str());
    playSound(sev == 1 ? 1 : 0);
    return true;
}

bool readVitals(Vitals& v, string& err) {
    char buf[64];
    GetWindowTextA(hmPulse, buf, 64); v.pulse = atoi(buf);
    GetWindowTextA(hmBp, buf, 64);    v.sbp = atoi(buf);
    GetWindowTextA(hmTemp, buf, 64);  for (char* p = buf; *p; p++) if (*p == ',') *p = '.';
    v.temp = atof(buf);
    GetWindowTextA(hmSpo2, buf, 64);  v.spo2 = atoi(buf);
    if (v.pulse < 20 || v.pulse > 250) { err = "Pulse must be between 20 and 250."; return false; }
    if (v.sbp < 40 || v.sbp > 300) { err = "Systolic blood pressure must be between 40 and 300."; return false; }
    if (v.temp < 30.0 || v.temp > 45.0) { err = "Temperature must be between 30 and 45 (Celsius)."; return false; }
    if (v.spo2 < 50 || v.spo2 > 100) { err = "Oxygen must be between 50 and 100 (%)."; return false; }
    return true;
}

void onMapCalc() {
    Vitals v; string err;
    if (!readVitals(v, err)) { playSound(5); setMapMsg(err); haveCalc = false; InvalidateRect(hMap, NULL, FALSE); return; }
    curTri = computeTriage(v);
    haveCalc = true;
    SendMessageA(hmFinal, CB_SETCURSEL, curTri.severity - 1, 0);   // automatic severity (user may change it)
    setMapMsg("Score " + to_string(curTri.total) + " -> severity " + to_string(curTri.severity)
        + " (" + severityName(curTri.severity) + ").",
        "The final severity box was set automatically. You can change it by hand.", "");
    InvalidateRect(hMap, NULL, FALSE);
}

void onMapAdd() {
    if (!haveCalc) { playSound(5); setMapMsg("Press 'Calculate score' first."); InvalidateRect(hMap, NULL, FALSE); return; }
    char buf[256];
    GetWindowTextA(hmName, buf, 256);
    string name = buf;
    size_t a = name.find_first_not_of(" \t");
    size_t b = name.find_last_not_of(" \t");
    name = (a == string::npos) ? "" : name.substr(a, b - a + 1);
    if (name.empty()) { playSound(5); setMapMsg("Please enter a name."); InvalidateRect(hMap, NULL, FALSE); return; }
    for (size_t i = 0; i < name.size(); i++) if (name[i] == '|') name[i] = ' ';
    GetWindowTextA(hmAge, buf, 256);
    int age = atoi(buf);
    if (age < 1 || age > 120) { playSound(5); setMapMsg("Please enter a valid age (1-120)."); InvalidateRect(hMap, NULL, FALSE); return; }

    int sel = (int)SendMessageA(hmFinal, CB_GETCURSEL, 0, 0);
    int sev = (sel < 0) ? curTri.severity : sel + 1;
    bool manual = (sev != curTri.severity);

    Patient p; bool returning = false; string msg;         // same path as the normal Add button
    if (!registerPatient(name, age, sev, 0, p, returning, msg)) {
        playSound(5); setMapMsg(msg); InvalidateRect(hMap, NULL, FALSE); return;
    }
    if (sev == 1) ambulanceX = -100;                        // header ambulance animation of the main window
    newPatientId = p.id; newFlashTicks = 30;
    afterChange();
    setStatus("Registered by vitals: Number " + to_string(p.id) + ", ID " + to_string(p.personId)
        + (returning ? " (returning patient)" : " (new patient)")
        + ", score " + to_string(curTri.total)
        + ", severity " + to_string(sev) + (manual ? " (changed by hand)" : " (automatic)"),
        severityColor(sev), severityText(sev));

    if (sev <= 2) {                                         // critical / emergency: send the ambulance
        int place = (int)SendMessageA(hmPlace, CB_GETCURSEL, 0, 0);
        if (place < 0) place = 0;
        dispatchAmbulance(place, sev);
    }
    else {
        playSound(0);
        setMapMsg("Patient " + name + " added with severity " + to_string(sev) + (manual ? " (changed by hand)." : " (automatic)."),
            "No ambulance needed for this level.", "");
    }
    SetWindowTextA(hmName, ""); SetWindowTextA(hmAge, "");
    haveCalc = false;
    InvalidateRect(hMap, NULL, FALSE);
}

void onMapGo() {
    int place = (int)SendMessageA(hmPlace, CB_GETCURSEL, 0, 0);
    if (place < 0) place = 0;
    int sel = (int)SendMessageA(hmFinal, CB_GETCURSEL, 0, 0);
    dispatchAmbulance(place, sel < 0 ? 1 : sel + 1);
    InvalidateRect(hMap, NULL, FALSE);
}

void onMapReset() {
    resetHospitals();
    ambActive = false; routePath.clear(); destHospital = -1; dijkstraDone = false;
    SendMessageA(hmLog, LB_RESETCONTENT, 0, 0);
    setMapMsg("Hospitals and map were reset.");
    InvalidateRect(hMap, NULL, FALSE);
}

void mapTimer() {
    mapTick++;
    time_t now = time(NULL);
    for (int h = 0; h < NHOSP; h++) {                       // free the beds whose time is over
        for (size_t i = 0; i < hosp[h].releases.size(); ) {
            if (hosp[h].releases[i] <= now) {
                hosp[h].releases.erase(hosp[h].releases.begin() + i);
                hosp[h].freeBeds++;
            }
            else i++;
        }
    }
    if (ambActive && routePath.size() >= 2) {               // move along the current road
        int u = routePath[routeSeg], v = routePath[routeSeg + 1];
        double dx = mapNodes[v].x - mapNodes[u].x, dy = mapNodes[v].y - mapNodes[u].y;
        double len = sqrt(dx * dx + dy * dy);
        routeT += 7.0 / len;                                // 7 pixels per tick
        if (routeT >= 1.0) {
            routeT = 0.0;
            routeSeg++;
            if (routeSeg >= (int)routePath.size() - 1) {    // arrived
                ambActive = false;
                ambPx = mapNodes[v].x; ambPy = mapNodes[v].y;
                mapMsg[1] = string("ARRIVED at ") + mapNodes[v].name + ". A bed is reserved for the patient.";
                playSound(2);
            }
        }
        if (ambActive) {
            int a = routePath[routeSeg], c = routePath[routeSeg + 1];
            ambPx = mapNodes[a].x + (mapNodes[c].x - mapNodes[a].x) * routeT;
            ambPy = mapNodes[a].y + (mapNodes[c].y - mapNodes[a].y) * routeT;
        }
    }
    InvalidateRect(hMap, NULL, FALSE);
}

bool edgeOnRoute(int a, int b) {
    for (size_t i = 0; i + 1 < routePath.size(); i++)
        if ((routePath[i] == a && routePath[i + 1] == b) || (routePath[i] == b && routePath[i + 1] == a)) return true;
    return false;
}

void drawMapWindow(HDC mem) {
    SetBkMode(mem, TRANSPARENT);
    fillBox(mem, 0, 0, MAP_CW, MAP_CH, bgColor);

    // ----- left: vitals labels and score table -----
    textAt(mem, 15, 12, "Vitals triage (score)", RGB(0, 90, 82), fontTitle);
    int ty = 340;
    drawCard(mem, 10, ty - 8, 420, ty + 138, "Score table");
    if (haveCalc) {
        textAt(mem, 20, ty + 18, "Pulse           " + to_string(curTri.pPulse) + " point(s)", RGB(40, 40, 40), fontUI);
        textAt(mem, 20, ty + 40, "Blood pressure  " + to_string(curTri.pBp) + " point(s)", RGB(40, 40, 40), fontUI);
        textAt(mem, 20, ty + 62, "Temperature     " + to_string(curTri.pTemp) + " point(s)", RGB(40, 40, 40), fontUI);
        textAt(mem, 20, ty + 84, "Oxygen          " + to_string(curTri.pSpo2) + " point(s)", RGB(40, 40, 40), fontUI);
        fillBox(mem, 20, ty + 106, 410, ty + 107, RGB(170, 215, 208));
        string tot = "Total " + to_string(curTri.total) + "  ->  severity " + to_string(curTri.severity)
            + " " + severityName(curTri.severity);
        fillBox(mem, 20, ty + 110, 410, ty + 132, severityColor(curTri.severity));
        textAt(mem, 28, ty + 111, tot + (curTri.redFlag ? "  (red flag)" : ""), severityText(curTri.severity), fontBold);
    }
    else {
        textAt(mem, 20, ty + 24, "Fill the vitals and press Calculate score.", RGB(110, 110, 110), fontUI);
        textAt(mem, 20, ty + 50, "0-2 = 5   3-4 = 4   5-6 = 3   7-8 = 2   9+ = 1", RGB(110, 110, 110), fontUI);
        textAt(mem, 20, ty + 72, "One extreme value (3 points) = at least severity 2.", RGB(110, 110, 110), fontUI);
    }
    for (int i = 0; i < 3; i++)
        if (!mapMsg[i].empty()) textAt(mem, 15, 560 + i * 22, mapMsg[i], i == 0 ? RGB(0, 90, 82) : RGB(60, 60, 60), i == 0 ? fontBold : fontUI);

    // ----- right: the map (graph) -----
    drawCard(mem, MAPX - 14, 8, MAP_CW - 8, 438, "City map (graph): roads = edges, minutes = weights");
    HPEN roadPen = CreatePen(PS_SOLID, 3, RGB(175, 185, 185));
    HPEN routePen = CreatePen(PS_SOLID, 6, RGB(233, 30, 120));
    for (int u = 0; u < NNODE; u++) {
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            if (v < u) continue;                                   // draw each road once
            bool onRoute = edgeOnRoute(u, v);
            HGDIOBJ op = SelectObject(mem, onRoute ? routePen : roadPen);
            MoveToEx(mem, MAPX + mapNodes[u].x, MAPY + mapNodes[u].y, NULL);
            LineTo(mem, MAPX + mapNodes[v].x, MAPY + mapNodes[v].y);
            SelectObject(mem, op);
        }
    }
    DeleteObject(roadPen);
    DeleteObject(routePen);
    for (int u = 0; u < NNODE; u++) {                              // weights in the middle of each road
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            if (v < u) continue;
            int mx = MAPX + (mapNodes[u].x + mapNodes[v].x) / 2;
            int my = MAPY + (mapNodes[u].y + mapNodes[v].y) / 2;
            fillBox(mem, mx - 9, my - 9, mx + 9, my + 9, RGB(255, 255, 255));
            textAt(mem, mx - 5, my - 9, to_string(adj[u][k].w), RGB(90, 90, 90), fontUI);
        }
    }
    for (int u = 0; u < NNODE; u++) {                              // nodes
        int x = MAPX + mapNodes[u].x, y = MAPY + mapNodes[u].y;
        if (u < NPLACE) {
            bool sel = (u == curPlace && dijkstraDone);
            HBRUSH br = CreateSolidBrush(sel ? RGB(247, 127, 0) : RGB(0, 150, 136));
            HGDIOBJ ob = SelectObject(mem, br);
            Ellipse(mem, x - 13, y - 13, x + 13, y + 13);
            SelectObject(mem, ob); DeleteObject(br);
            textAt(mem, x - 24, y + 15, mapNodes[u].name, RGB(0, 90, 82), fontBold);
        }
        else if (u < FIRST_HOSP) {
            HBRUSH br = CreateSolidBrush(RGB(150, 160, 160));
            HGDIOBJ ob = SelectObject(mem, br);
            Ellipse(mem, x - 6, y - 6, x + 6, y + 6);
            SelectObject(mem, ob); DeleteObject(br);
        }
        else {
            int h = hospitalIndexOfNode(u);
            bool full = (hosp[h].freeBeds == 0);
            HBRUSH br = CreateSolidBrush(RGB(255, 255, 255));
            HPEN pen = CreatePen(PS_SOLID, 3, full ? RGB(214, 40, 57) : RGB(76, 175, 80));
            HGDIOBJ ob = SelectObject(mem, br), op = SelectObject(mem, pen);
            Rectangle(mem, x - 16, y - 16, x + 16, y + 16);
            SelectObject(mem, ob); SelectObject(mem, op);
            DeleteObject(br); DeleteObject(pen);
            textAt(mem, x - 6, y - 10, "H", RGB(214, 40, 57), fontBold);
            textAt(mem, x - 34, y + 18, mapNodes[u].name, RGB(0, 90, 82), fontBold);
            textAt(mem, x - 22, y + 36, to_string(hosp[h].freeBeds) + "/" + to_string(hosp[h].capacity) + (full ? " FULL" : " free"),
                full ? RGB(214, 40, 57) : RGB(40, 120, 50), fontUI);
        }
        if (dijkstraDone && distTo[u] < INF_DIST)                  // distance found by Dijkstra
            textAt(mem, x + 14, y - 26, "d=" + to_string(distTo[u]), RGB(25, 90, 200), fontBold);
    }

    // ambulance
    if (!routePath.empty()) {
        int ax = MAPX + (int)ambPx, ay = MAPY + (int)ambPy;
        fillBox(mem, ax - 15, ay - 18, ax + 15, ay - 2, RGB(255, 255, 255));
        fillBox(mem, ax - 15, ay - 18, ax + 15, ay - 16, RGB(214, 40, 57));
        fillBox(mem, ax - 15, ay - 4, ax + 15, ay - 2, RGB(214, 40, 57));
        fillBox(mem, ax - 2, ay - 15, ax + 2, ay - 5, RGB(214, 40, 57));   // red cross
        fillBox(mem, ax - 6, ay - 11, ax + 6, ay - 9, RGB(214, 40, 57));
        if (ambActive && (mapTick / 4) % 2 == 0) fillBox(mem, ax - 4, ay - 24, ax + 4, ay - 19, RGB(255, 60, 60));  // siren light
        else if (ambActive) fillBox(mem, ax - 4, ay - 24, ax + 4, ay - 19, RGB(40, 100, 255));
    }

    // ----- bottom: hospital table and Dijkstra steps -----
    drawCard(mem, MAPX - 14, 446, MAPX + 310, MAP_CH - 10, "Hospitals (free beds)");
    for (int h = 0; h < NHOSP; h++) {
        int y = 476 + h * 28;
        bool full = (hosp[h].freeBeds == 0);
        textAt(mem, MAPX - 4, y, mapNodes[hosp[h].node].name, RGB(40, 40, 40), fontUI);
        fillBox(mem, MAPX + 110, y + 2, MAPX + 250, y + 20, RGB(228, 238, 236));
        fillBox(mem, MAPX + 110, y + 2, MAPX + 110 + 140 * hosp[h].freeBeds / hosp[h].capacity, y + 20,
            full ? RGB(214, 40, 57) : RGB(76, 175, 80));
        textAt(mem, MAPX + 258, y, to_string(hosp[h].freeBeds) + "/" + to_string(hosp[h].capacity), full ? RGB(214, 40, 57) : RGB(40, 40, 40), fontBold);
    }
    textAt(mem, MAPX - 4, 592, "A bed taken by an ambulance is free again after " + to_string(HOSP_BED_SECONDS) + " s.", RGB(110, 110, 110), fontUI);
    textAt(mem, MAPX + 330, 448, "Dijkstra steps (shortest time first)", RGB(0, 90, 82), fontBold);
}

LRESULT CALLBACK MapWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        make("STATIC", "Name:", 0, 15, 54, 130, 24, hwnd, 0);
        hmName = make("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 160, 50, 200, 28, hwnd, ID_M_NAME);
        make("STATIC", "Age:", 0, 15, 88, 130, 24, hwnd, 0);
        hmAge = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 160, 84, 70, 28, hwnd, ID_M_AGE);
        make("STATIC", "Pulse (beats/min):", 0, 15, 122, 140, 24, hwnd, 0);
        hmPulse = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 160, 118, 70, 28, hwnd, ID_M_PULSE);
        make("STATIC", "Blood pressure (top):", 0, 15, 156, 145, 24, hwnd, 0);
        hmBp = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 160, 152, 70, 28, hwnd, ID_M_BP);
        make("STATIC", "Temperature (C):", 0, 15, 190, 140, 24, hwnd, 0);
        hmTemp = make("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 160, 186, 70, 28, hwnd, ID_M_TEMP);
        make("STATIC", "Oxygen SpO2 (%):", 0, 15, 224, 140, 24, hwnd, 0);
        hmSpo2 = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 160, 220, 70, 28, hwnd, ID_M_SPO2);

        make("BUTTON", "Calculate score", BS_PUSHBUTTON, 15, 258, 150, 32, hwnd, ID_M_CALC);
        make("BUTTON", "Add patient", BS_PUSHBUTTON, 175, 258, 150, 32, hwnd, ID_M_ADD);
        make("STATIC", "Final severity:", 0, 15, 300, 110, 24, hwnd, 0);
        hmFinal = make("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 125, 296, 295, 200, hwnd, ID_M_FINAL);
        const char* levels[5] = {
            "1 - Critical", "2 - Emergency", "3 - Urgent", "4 - Less urgent", "5 - Minor" };
        for (int i = 0; i < 5; i++) SendMessageA(hmFinal, CB_ADDSTRING, 0, (LPARAM)levels[i]);
        SendMessageA(hmFinal, CB_SETCURSEL, 0, 0);

        make("STATIC", "Accident place:", 0, 15, 486, 110, 24, hwnd, 0);
        hmPlace = make("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 125, 482, 200, 200, hwnd, ID_M_PLACE);
        for (int i = 0; i < NPLACE; i++) SendMessageA(hmPlace, CB_ADDSTRING, 0, (LPARAM)mapNodes[i].name);
        SendMessageA(hmPlace, CB_SETCURSEL, 0, 0);
        make("BUTTON", "Send ambulance (nearest free bed)", BS_PUSHBUTTON, 15, 516, 290, 32, hwnd, ID_M_GO);
        make("BUTTON", "Reset", BS_PUSHBUTTON, 315, 516, 105, 32, hwnd, ID_M_RESET);

        hmLog = make("LISTBOX", "", WS_BORDER | WS_VSCROLL | LBS_NOSELECT | LBS_NOINTEGRALHEIGHT, MAPX + 330, 474, 330, 170, hwnd, ID_M_LOG);
        SetTimer(hwnd, 1, 40, NULL);
        return 0;
    }
    case WM_TIMER:
        mapTimer();
        return 0;
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        SetBkColor(dc, bgColor);
        SetTextColor(dc, RGB(0, 90, 82));
        return (LRESULT)bgBrush;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        HDC mem = CreateCompatibleDC(dc);                          // double buffer: no flicker
        HBITMAP bmp = CreateCompatibleBitmap(dc, MAP_CW, MAP_CH);
        HGDIOBJ old = SelectObject(mem, bmp);
        drawMapWindow(mem);
        BitBlt(dc, 0, 0, MAP_CW, MAP_CH, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (HIWORD(wp) == EN_CHANGE && id >= ID_M_PULSE && id <= ID_M_SPO2) { haveCalc = false; return 0; }
        switch (id) {
        case ID_M_CALC:  onMapCalc();  break;
        case ID_M_ADD:   onMapAdd();   break;
        case ID_M_GO:    onMapGo();    break;
        case ID_M_RESET: onMapReset(); break;
        }
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        hMap = NULL;                                               // do NOT quit: only this window closes
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openMapWindow(HWND owner) {
    if (hMap) { ShowWindow(hMap, SW_RESTORE); SetForegroundWindow(hMap); return; }
    buildMap();
    static bool hospReady = false;
    if (!hospReady) { resetHospitals(); hospReady = true; }
    RECT r = { 0, 0, MAP_CW, MAP_CH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    AdjustWindowRect(&r, style, FALSE);
    hMap = CreateWindowA("HospitalMapWnd", "Ambulance map and vitals triage", style | WS_VISIBLE,
        40, 20, r.right - r.left, r.bottom - r.top, owner, NULL, GetModuleHandleA(NULL), NULL);
}

// ===== PART 17E: the permanent ID card and the medical history window (V7) =====
// A third window, opened by the two new buttons. It shows one person:
//   * his permanent ID, big, with his name, his first visit, his last visit and how many visits,
//   * the timeline of every visit (date, age, severity, department, treatment, outcome).
// "ID card" finds the person by the NAME in the Name box, "Medical history" by the ID in the
// Person ID box. Both open this same window: the record is one thing, the two buttons are two doors.

const int REC_CW = 780, REC_CH = 600;
HWND hRecord = NULL;                           // the window (NULL = closed)
int recPersonId = 0;                           // which person it is showing
string recSubtitle = "";                       // second line of the header
HWND hRecId, hRecName, hRecDates, hRecNow, hRecList;

void fillRecordWindow() {                      // copy one person into the controls
    PersonRec* per = registry.findById(recPersonId);
    if (!per) {
        SetWindowTextA(hRecId, "ID -");
        SetWindowTextA(hRecName, "Name:  -");
        SetWindowTextA(hRecDates, "");
        SetWindowTextA(hRecNow, "");
        SendMessageA(hRecList, LB_RESETCONTENT, 0, 0);
        return;
    }
    char buf[512];
    snprintf(buf, sizeof(buf), "ID %d", per->id);
    SetWindowTextA(hRecId, buf);
    SetWindowTextA(hRecName, ("Name:  " + per->name).c_str());
    snprintf(buf, sizeof(buf), "First visit:  %s        Last visit:  %s        Visits:  %d",
        formatDate(per->firstVisit).c_str(), formatDate(per->lastVisit).c_str(), per->visits);
    SetWindowTextA(hRecDates, buf);

    string now = "not in the queue right now";
    for (Node* n = records.first(); n; n = n->next)
        if (n->data.personId == per->id) {
            if (!n->data.treated)
                now = "waiting now as Number " + to_string(n->data.id)
                + " (" + severityName(n->data.severity) + ")";
            else
                now = "Number " + to_string(n->data.id) + " was treated";
        }
    SetWindowTextA(hRecNow, ("Now:  " + now).c_str());

    SendMessageA(hRecList, LB_RESETCONTENT, 0, 0);
    for (size_t i = 0; i < per->history.size(); i++) {
        const Visit& v = per->history[i];
        string row = "No. " + to_string(v.number) + "  |  " + formatDateTime(v.when)
            + "  |  age " + to_string(v.age) + "  |  "
            + to_string(v.severity) + " " + severityName(v.severity) + "  |  "
            + v.department + "  |  " + v.treatment + "  |  " + v.outcome;
        int k = (int)SendMessageA(hRecList, LB_ADDSTRING, 0, (LPARAM)row.c_str());
        SendMessageA(hRecList, LB_SETITEMDATA, k, (LPARAM)(v.severity & 0xFF));
    }
    SendMessageA(hRecList, LB_SETTOPINDEX, 0, 0);
}

void drawRecordItem(DRAWITEMSTRUCT* d) {       // one coloured line per visit
    if (d->itemID == (UINT)-1) return;
    char text[512];
    SendMessageA(d->hwndItem, LB_GETTEXT, d->itemID, (LPARAM)text);
    int sev = (int)d->itemData;
    if (sev < 1 || sev > 5) sev = 5;
    HBRUSH b = CreateSolidBrush(severityColor(sev));
    FillRect(d->hDC, &d->rcItem, b);
    DeleteObject(b);
    RECT edge = d->rcItem;
    edge.top = edge.bottom - 2;
    FillRect(d->hDC, &edge, (HBRUSH)GetStockObject(WHITE_BRUSH));
    if (d->itemState & ODS_SELECTED) {
        HPEN pen = CreatePen(PS_SOLID, 3, RGB(40, 40, 40));
        HGDIOBJ op = SelectObject(d->hDC, pen);
        HGDIOBJ ob = SelectObject(d->hDC, GetStockObject(NULL_BRUSH));
        Rectangle(d->hDC, d->rcItem.left + 1, d->rcItem.top + 1, d->rcItem.right - 1, d->rcItem.bottom - 1);
        SelectObject(d->hDC, ob);
        SelectObject(d->hDC, op);
        DeleteObject(pen);
    }
    SetBkMode(d->hDC, TRANSPARENT);
    SetTextColor(d->hDC, severityText(sev));
    HGDIOBJ oldF = SelectObject(d->hDC, fontUI);
    RECT tr = d->rcItem;
    tr.left += 10;
    DrawTextA(d->hDC, text, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(d->hDC, oldF);
}

LRESULT CALLBACK RecordWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        hRecId = make("STATIC", "", SS_LEFT, 20, 78, 300, 48, hwnd, 0);
        SendMessageA(hRecId, WM_SETFONT, (WPARAM)fontBig, TRUE);
        hRecName = make("STATIC", "", SS_LEFT, 330, 82, 430, 24, hwnd, 0);
        hRecDates = make("STATIC", "", SS_LEFT, 20, 134, 740, 24, hwnd, 0);
        hRecNow = make("STATIC", "", SS_LEFT, 20, 158, 740, 24, hwnd, 0);
        make("STATIC", "Medical history - one line per visit: Number | date | age | severity | department | treatment | outcome",
            SS_LEFT, 20, 196, 740, 22, hwnd, 0);
        hRecList = make("LISTBOX", "", WS_BORDER | WS_VSCROLL | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY,
            20, 222, 740, 340, hwnd, 0);
        SendMessageA(hRecList, LB_SETITEMHEIGHT, 0, 26);
        return 0;
    }
    case WM_MEASUREITEM: {
        MEASUREITEMSTRUCT* m = (MEASUREITEMSTRUCT*)lp;
        m->itemHeight = 26;
        return TRUE;
    }
    case WM_DRAWITEM:
        drawRecordItem((DRAWITEMSTRUCT*)lp);
        return TRUE;
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        SetBkColor(dc, bgColor);
        SetTextColor(dc, RGB(0, 90, 82));
        return (LRESULT)bgBrush;
    }
    case WM_ERASEBKGND: {
        RECT r;
        GetClientRect(hwnd, &r);
        FillRect((HDC)wp, &r, bgBrush);
        return 1;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT r;
        GetClientRect(hwnd, &r);
        FillRect(dc, &r, bgBrush);
        RECT hdr = { 0, 0, r.right, 64 };
        HBRUSH teal = CreateSolidBrush(RGB(0, 150, 136));
        FillRect(dc, &hdr, teal);
        DeleteObject(teal);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        HGDIOBJ oldF = SelectObject(dc, fontTitle);
        TextOutA(dc, 20, 6, "Patient record", 14);
        SelectObject(dc, fontUI);
        TextOutA(dc, 22, 38, recSubtitle.c_str(), (int)recSubtitle.size());
        SelectObject(dc, oldF);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        hRecord = NULL;                            // only this window closes, the program keeps running
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openRecordWindow(HWND owner, int personId, const string& subtitle) {
    recPersonId = personId;
    recSubtitle = subtitle;
    string title = "Patient record - ID " + to_string(personId);
    if (hRecord) {
        fillRecordWindow();
        SetWindowTextA(hRecord, title.c_str());
        InvalidateRect(hRecord, NULL, TRUE);
        ShowWindow(hRecord, SW_RESTORE);
        SetForegroundWindow(hRecord);
        return;
    }
    RECT r = { 0, 0, REC_CW, REC_CH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    AdjustWindowRect(&r, style, FALSE);
    hRecord = CreateWindowA("HospitalRecordWnd", title.c_str(), style | WS_VISIBLE,
        80, 40, r.right - r.left, r.bottom - r.top,
        owner, NULL, GetModuleHandleA(NULL), NULL);
    if (hRecord) {
        fillRecordWindow();
        InvalidateRect(hRecord, NULL, TRUE);
    }
}

// Who is the user talking about? the Person ID box first, then the name in the Name box.
int resolvePersonForUi(string& err) {
    char buf[256];
    GetWindowTextA(hPersonId, buf, 256);
    if (buf[0]) {
        int id = atoi(buf);
        if (id > 0) {
            if (!registry.findById(id)) { err = "There is no person with ID " + to_string(id) + "."; return 0; }
            return id;
        }
    }
    GetWindowTextA(hName, buf, 256);
    string name = cleanName(buf);
    if (name.empty()) {
        err = "Type a name in the Name box, or a permanent ID in the Person ID box.";
        return 0;
    }
    vector<PersonRec*> hits = registry.findByKey(normalizeName(name));
    if (hits.empty()) {
        err = name + " is not in the registry yet. The next new person gets ID " + to_string(nextPersonId) + ".";
        return 0;
    }
    if (hits.size() > 1) {
        err = to_string((int)hits.size()) + " registered people are called " + name + " (IDs";
        for (size_t i = 0; i < hits.size() && i < 6; i++) err += " " + to_string(hits[i]->id);
        err += "). Type the one you want in the Person ID box.";
        return 0;
    }
    return hits[0]->id;
}

void onIdCard(HWND hwnd) {                     // "ID card": find the person by NAME
    string err;
    int id = resolvePersonForUi(err);
    if (id <= 0) { playSound(5); statusError(err); return; }
    PersonRec* per = registry.findById(id);
    if (!per) { playSound(5); statusError("That person is not in the registry."); return; }
    SetWindowTextA(hPersonId, to_string(id).c_str());        // the ID lands in its box
    openRecordWindow(hwnd, id, "Permanent ID card - this identity never changes");
    playSound(7);
    statusOk(per->name + " = permanent ID " + to_string(id) + ", " + to_string(per->visits)
        + " visit(s) since " + formatDate(per->firstVisit) + ".");
}

void onHistory(HWND hwnd) {                    // "Medical history": the timeline of one ID
    string err;
    int id = resolvePersonForUi(err);
    if (id <= 0) { playSound(5); statusError(err); return; }
    PersonRec* per = registry.findById(id);
    if (!per) { playSound(5); statusError("That person is not in the registry."); return; }
    SetWindowTextA(hPersonId, to_string(id).c_str());
    openRecordWindow(hwnd, id, "Medical history - every visit, oldest first");
    playSound(7);
    statusOk("ID " + to_string(id) + " (" + per->name + "): " + to_string(per->visits)
        + " visit(s), last on " + formatDate(per->lastVisit) + ".");
}

// ===== PART 17F: the visual waiting room (V8) =====
// A new strip under the hospital floor. Every WAITING patient is a small figure, and where the
// figure stands IS his place in the queue: #1 stands at the door, so the priority queue can be
// read at a glance. The urgent patients (priority queue) are on the right, then a dashed line,
// then the normal patients (FIFO queue), which is exactly the order in which they will be treated.
//
// Data structure: a small fixed ARRAY of positions (Number -> x). Every 40 ms each figure moves a
// quarter of the way to its new place, so when somebody is treated the whole line slides one step
// towards the door instead of jumping.

const int WAIT_Y = 846;                  // top of the new strip
const int WAIT_H = 122;                  // height of the strip
const int WAIT_MAX = 26;                 // how many figures fit on the strip
const int WAIT_SLOT = 44;                // space between two figures
const int WAIT_DOOR = 1226;              // x of the first place (at the door)
const int WAIT_FEET = 940;               // the line the figures stand on

struct WaiterPos { int number; double x; };
WaiterPos waitPos[WAIT_MAX];
int waitPosCount = 0;

// V9: a patient who has just been treated walks to the door before he disappears.
struct Leaver { int number; double x; int sev; int wait; int call; };
Leaver leavers[6];
int leaverCount = 0;
int doorCallTicks = 0;                   // the doctor in the doorway raises his hand

int waitOrder[64];                       // the treatment order, rebuilt every frame
int waitOrderCount = 0;
int waitUrgentCount = 0;                 // how many of them come from the priority queue

void buildWaitOrder() {                  // priority queue first, then the FIFO queue
    waitOrderCount = 0;
    priority_queue<Patient, vector<Patient>, Compare> tu = urgentQ;      // copies: the real queues stay
    while (!tu.empty() && waitOrderCount < 64) { waitOrder[waitOrderCount++] = tu.top().id; tu.pop(); }
    waitUrgentCount = waitOrderCount;
    queue<Patient> tn = normalQ;
    while (!tn.empty() && waitOrderCount < 64) { waitOrder[waitOrderCount++] = tn.front().id; tn.pop(); }
}

int findWaiter(int number) {             // linear search in a table of at most 26 entries
    for (int i = 0; i < waitPosCount; i++) if (waitPos[i].number == number) return i;
    return -1;
}

int waiterRank(int number) {
    for (int i = 0; i < waitOrderCount; i++) if (waitOrder[i] == number) return i + 1;
    return 0;
}

void stepWaiters() {                     // called every 40 ms
    if (deathBannerTicks > 0) deathBannerTicks--;
    buildWaitOrder();
    for (int i = 0; i < waitOrderCount && i < WAIT_MAX; i++) {
        double target = (double)(WAIT_DOOR - i * WAIT_SLOT);
        int k = findWaiter(waitOrder[i]);
        if (k < 0) {                     // a new patient: he walks in from the door
            for (int q = 0; q < leaverCount; ) {                 // V9: unless he is still walking out
                if (leavers[q].number == waitOrder[i]) leavers[q] = leavers[--leaverCount];
                else q++;
            }
            if (waitPosCount < WAIT_MAX) {
                waitPos[waitPosCount].number = waitOrder[i];
                waitPos[waitPosCount].x = (double)(WAIT_DOOR + WAIT_SLOT * 2);
                waitPosCount++;
            }
        }
        else {
            waitPos[k].x += (target - waitPos[k].x) * 0.25;         // glide towards the new place
        }
    }
    int w = 0;                           // forget the ones who are no longer waiting
    for (int i = 0; i < waitPosCount; i++) {
        bool still = false;
        for (int j = 0; j < waitOrderCount; j++) if (waitOrder[j] == waitPos[i].number) { still = true; break; }
        if (still) { waitPos[w++] = waitPos[i]; continue; }
        // V9: he left the line. If he left it because he was TREATED, he walks to the door first.
        Node* gone = records.find(waitPos[i].number);
        if (gone && gone->data.treated && leaverCount < 6) {
            leavers[leaverCount].number = waitPos[i].number;
            leavers[leaverCount].x = waitPos[i].x;
            leavers[leaverCount].sev = gone->data.severity;
            leavers[leaverCount].wait = 0;
            leavers[leaverCount].call = 0;
            leaverCount++;
        }
    }
    waitPosCount = w;

    // V9: the walk to the door, then the doctor calls him in
    if (doorCallTicks > 0) doorCallTicks--;
    for (int i = 0; i < leaverCount; ) {
        Leaver& L = leavers[i];
        if (L.wait > 0) {                                       // standing in the doorway, being called
            L.wait--;
            // the chime waits for the speaker: the "treated" sound is still playing when a #1 is called,
            // so we retry for a few frames instead of losing the chime
            if (L.call && L.wait > 2 && InterlockedCompareExchange(&soundBusy, 0, 0) == 0) {
                playSound(10);
                L.call = 0;
                doorCallTicks = 26;                             // the doctor raises his hand
            }
            if (L.wait == 0) { leavers[i] = leavers[--leaverCount]; continue; }
        }
        else {
            L.x += 5.5;                                         // walking
            if (L.x >= WAIT_DOOR + 24) {                        // he reached the door
                L.x = WAIT_DOOR + 24;
                L.wait = 30;                                    // the doctor calls him in
                L.call = 1;
            }
        }
        i++;
    }
}

int waiterAtPoint(int mx, int my) {      // which waiting patient is under the mouse? 0 = none
    if (my < WAIT_FEET - 42 || my > WAIT_FEET + 6) return 0;
    for (int i = 0; i < waitPosCount; i++)
        if (mx > (int)waitPos[i].x - 14 && mx < (int)waitPos[i].x + 14) return waitPos[i].number;
    return 0;
}

void drawWaitingRoom(HDC dc) {
    drawCard(dc, 10, WAIT_Y + 4, 1310, WAIT_Y + WAIT_H - 4,
        (string("Queue line  -  where a patient stands is his place in the queue: #1 is at the door")).c_str());

    // the door the next patient walks through
    fillBox(dc, 1246, 900, 1300, 950, RGB(226, 240, 238));
    fillBox(dc, 1246, 900, 1300, 906, RGB(0, 150, 136));
    textCenter(dc, 1273, 884, "NEXT", RGB(0, 90, 82), fontSmall);
    fillBox(dc, 1252, 926, 1256, 934, RGB(0, 90, 82));           // the handle
    drawFigure(dc, 1276, WAIT_FEET, RGB(255, 255, 255), 1, -1.0, (animTick / 20) % 3 - 1);   // V9: the doctor
    if (doorCallTicks > 0) {                                     // V9: he calls the patient in
        lineAt(dc, 1282, WAIT_FEET - 17, 1294, WAIT_FEET - 26, 2, RGB(60, 70, 90));
        shapeCircle(dc, 1292, WAIT_FEET - 31, 1298, WAIT_FEET - 25, RGB(255, 224, 190), RGB(60, 70, 90));
    }
    lineAt(dc, 30, WAIT_FEET + 1, 1240, WAIT_FEET + 1, 1, RGB(200, 225, 220));

    if (waitOrderCount == 0) {
        textCenter(dc, 640, WAIT_FEET - 34, "Nobody is waiting. Every bed is free.", RGB(130, 160, 155), fontBold);
        return;
    }

    // dashed line between the priority queue and the FIFO queue
    if (waitUrgentCount > 0 && waitUrgentCount < waitOrderCount && waitUrgentCount < WAIT_MAX) {
        int dx = WAIT_DOOR - waitUrgentCount * WAIT_SLOT + WAIT_SLOT / 2;
        for (int y = 902; y < WAIT_FEET; y += 7) lineAt(dc, dx, y, dx, y + 3, 1, RGB(150, 190, 185));
        textCenter(dc, dx + 58, 948, "priority queue", RGB(0, 120, 110), fontSmall);
        textCenter(dc, dx - 58, 948, "FIFO queue", RGB(140, 140, 140), fontSmall);
    }

    // the figures: colour = severity, number above the head = place in the queue
    for (int i = 0; i < waitPosCount; i++) {
        Node* n = records.find(waitPos[i].number);
        int sev = n ? n->data.severity : 5;
        int cx = (int)waitPos[i].x;
        if (sev == 1) {                                          // a critical patient has a red halo
            int g = 2 + (animTick / 4) % 3;
            shapeCircle(dc, cx - 19 - g, WAIT_FEET - 37 - g, cx + 19 + g, WAIT_FEET + 1 + g,
                blend(RGB(214, 40, 57), RGB(255, 255, 255), 72),
                blend(RGB(214, 40, 57), RGB(255, 255, 255), 55));
        }
        // V9: idle life. Every patient breathes, shifts his weight and looks around, each on his own
        // rhythm (the phase comes from his Number, so no two figures move together). Nothing fast.
        double ph = waitPos[i].number * 0.7;
        int bob = (int)(sin(animTick * 0.060 + ph) * 1.3);      // breathing
        int sway = (int)(sin(animTick * 0.031 + ph * 1.7) * 1.6); // weight shift
        int look = (int)(sin(animTick * 0.017 + ph * 2.3) * 2.2); // a glance
        drawFigure(dc, cx + sway, WAIT_FEET + bob, severityColor(sev), 0, -1.0, look);
        textCenter(dc, cx, WAIT_FEET - 58, "#" + to_string(waiterRank(waitPos[i].number)),
            RGB(0, 90, 82), fontBold);
    }
    for (int i = 0; i < leaverCount; i++)                        // V9: the ones walking to the door
        drawFigure(dc, (int)leavers[i].x, WAIT_FEET, severityColor(leavers[i].sev), 0, animTick * 0.45);
    if (waitOrderCount > WAIT_MAX)
        textCenter(dc, 90, WAIT_FEET - 34, "+" + to_string(waitOrderCount - WAIT_MAX) + " more waiting",
            RGB(0, 90, 82), fontBold);
    if (deathBannerTicks > 0) {                                  // V8: a death must be seen
        fillBox(dc, 14, 942, 1306, 962, RGB(62, 22, 26));
        textCenter(dc, 660, 946, deathBannerText, RGB(255, 205, 205), fontBold);
    }
}

// ===== PART 17G: the live vitals monitor (V8) =====
// Click a patient (a row in one of the three lists, or a figure in the queue line) and this window
// opens: a dark monitor with a pulse line that is drawn again every 40 ms.
// The heart rate and the amplitude come from the severity (critical = fast and big, minor = calm),
// and a critical patient flashes and beeps through the sound path of the project.
// Data structure: RING BUFFER of 480 samples (a fixed array, the newest overwrites the oldest)
// + a small ARRAY that maps severity -> heart rate and amplitude.

const int VIT_CW = 660, VIT_CH = 430;
const int VIT_TRACE = 480;               // samples kept in the ring buffer
const int VIT_PER_FRAME = 8;             // samples pushed every 40 ms (about 200 per second)
HWND hVitals = NULL;
int vitNumber = 0;                       // the Number of the patient on the screen
int vitPersonId = 0;                     // his permanent ID (to recognise his death record)
float vitTrace[VIT_TRACE];
int vitHead = 0;                         // where the next sample is written
int vitCount = 0;                        // how many samples are stored
double vitPhase = 0.0;                   // where we are inside one heartbeat
int vitTick = 0;

int heartRate(int sev, bool treated) {   // beats per minute
    if (treated) return 72;
    switch (sev) {
    case 1: return 148;
    case 2: return 118;
    case 3: return 96;
    case 4: return 84;
    default: return 74;
    }
}

double heartAmp(int sev, bool treated) { // how tall the line is
    if (treated) return 0.45;
    switch (sev) {
    case 1: return 1.00;
    case 2: return 0.85;
    case 3: return 0.72;
    case 4: return 0.60;
    default: return 0.50;
    }
}

double waveAt(double t, double amp) {    // one heartbeat: P wave, QRS spike, T wave (t = 0..1)
    double v = 0.0;
    if (t < 0.10)       v = 0.18 * sin(t / 0.10 * 3.14159265);            // P
    else if (t < 0.20)  v = 0.0;
    else if (t < 0.235) v = -0.15 * (t - 0.20) / 0.035;                   // Q
    else if (t < 0.26)  v = -0.15 + 1.15 * (t - 0.235) / 0.025;           // R (the spike)
    else if (t < 0.30)  v = 1.00 - 1.35 * (t - 0.26) / 0.04;              // S
    else if (t < 0.33)  v = -0.35 + 0.35 * (t - 0.30) / 0.03;
    else if (t < 0.55)  v = 0.30 * sin((t - 0.33) / 0.22 * 3.14159265);   // T
    return v * amp;
}

void pushTrace(float v) {                // RING BUFFER: O(1), memory never grows
    vitTrace[vitHead] = v;
    vitHead = (vitHead + 1) % VIT_TRACE;
    if (vitCount < VIT_TRACE) vitCount++;
}

void vitalsTick() {                      // 40 ms
    vitTick++;
    Node* n = records.find(vitNumber);
    int sev = n ? n->data.severity : 0;
    bool treated = (n == NULL) || n->data.treated;
    int bpm = heartRate(sev, treated);
    double amp = heartAmp(sev, treated);
    if (findDeath(vitNumber, vitPersonId)) {                           // he died: a flat line
        for (int s = 0; s < VIT_PER_FRAME; s++) pushTrace(0.0f);
        if (hVitals) InvalidateRect(hVitals, NULL, FALSE);
        return;
    }
    double perBeat = 60.0 * (VIT_PER_FRAME * 25.0) / (double)bpm;      // samples in one beat
    for (int s = 0; s < VIT_PER_FRAME; s++) {
        vitPhase += 1.0 / perBeat;
        if (vitPhase >= 1.0) vitPhase -= 1.0;
        double v = waveAt(vitPhase, amp) + 0.02 * sin(vitTick * 0.7 + s);   // a little life
        pushTrace((float)v);
    }
    if (!treated && sev == 1 && vitTick % 25 == 0) playSound(8);      // one beep every second
    if (hVitals) InvalidateRect(hVitals, NULL, FALSE);
}

void drawVitals(HDC dc) {
    RECT all = { 0, 0, VIT_CW, VIT_CH };
    HBRUSH bg = CreateSolidBrush(RGB(8, 12, 16));
    FillRect(dc, &all, bg);
    DeleteObject(bg);

    Node* n = records.find(vitNumber);
    int sev = n ? n->data.severity : 0;
    bool treated = (n == NULL) || n->data.treated;
    DeathRec* drec = findDeath(vitNumber, vitPersonId);
    COLORREF line = RGB(120, 180, 150);
    if (drec) line = RGB(90, 120, 130);
    if (!treated && !drec) {
        if (sev == 1)      line = RGB(255, 70, 70);
        else if (sev == 2) line = RGB(255, 150, 50);
        else if (sev == 3) line = RGB(240, 215, 60);
        else if (sev == 4) line = RGB(70, 230, 130);
        else               line = RGB(90, 200, 225);
    }

    // grid of a real monitor
    for (int x = 0; x < VIT_CW; x += 30) lineAt(dc, x, 74, x, 356, 1, RGB(0, 50, 38));
    for (int y = 74; y <= 356; y += 28) lineAt(dc, 0, y, VIT_CW, y, 1, RGB(0, 50, 38));

    SetBkMode(dc, TRANSPARENT);
    // top bar
    fillBox(dc, 0, 0, VIT_CW, 60, RGB(14, 20, 26));
    string who = n ? n->data.name : (drec ? drec->name : string("?"));
    if (who.size() > 24) who = who.substr(0, 24);
    string title = n ? (who + "   -   Number " + to_string(n->data.id) + "   -   ID "
        + to_string(n->data.personId))
        : (drec ? (who + "   -   Number " + to_string(drec->number) + "   -   ID "
            + to_string(drec->personId))
            : ("Number " + to_string(vitNumber) + " left the queue"));
    textAt(dc, 16, 8, title, RGB(230, 245, 242), fontBold);
    string sub = n ? (string("severity ") + severityName(n->data.severity) + "   -   "
        + (treated ? string("already treated (calm trace)")
            : (n->data.waitStart ? ("waiting " + mmss((long)(time(NULL) - n->data.waitStart)))
                : string("waiting"))))
        : (drec ? string("died in the queue - this is his last trace") : string("no patient"));
    textAt(dc, 16, 32, sub, RGB(120, 190, 180), fontUI);
    if (n && !treated) {
        RECT pill = { VIT_CW - 190, 12, VIT_CW - 16, 48 };
        HBRUSH pb = CreateSolidBrush(severityColor(n->data.severity));
        FillRect(dc, &pill, pb);
        DeleteObject(pb);
        textCenter(dc, VIT_CW - 103, 20, severityName(n->data.severity), severityText(n->data.severity), fontBold);
    }

    // the pulse line (ring buffer, oldest on the left)
    if (vitCount > 1) {
        HPEN pen = CreatePen(PS_SOLID, 2, line);
        HGDIOBJ op = SelectObject(dc, pen);
        int mid = 215, half = 118;
        bool first = true;
        for (int i = 0; i < vitCount; i++) {
            float v = vitTrace[(vitHead - vitCount + i + VIT_TRACE) % VIT_TRACE];
            int x = 10 + i * (VIT_CW - 20) / (VIT_TRACE - 1);
            int y = mid - (int)(v * half);
            if (first) { MoveToEx(dc, x, y, NULL); first = false; }
            else LineTo(dc, x, y);
        }
        SelectObject(dc, op);
        DeleteObject(pen);
    }

    // bottom bar: the numbers
    fillBox(dc, 0, 362, VIT_CW, VIT_CH, RGB(14, 20, 26));
    int bpm = heartRate(sev, treated);
    textAt(dc, 16, 372, "HR", RGB(120, 190, 180), fontUI);
    textAt(dc, 52, 364, to_string(bpm), line, fontBig);
    textAt(dc, 160, 388, "beats / minute", RGB(120, 190, 180), fontUI);
    textAt(dc, 330, 372, "line height = severity", RGB(120, 190, 180), fontUI);
    textAt(dc, 330, 394, "green calm  ->  red critical", RGB(90, 150, 140), fontSmall);

    if (drec) {                                                      // V8: time of death
        RECT bar = { 0, 60, VIT_CW, 96 };
        HBRUSH rb = CreateSolidBrush(RGB(40, 44, 50));
        FillRect(dc, &bar, rb);
        DeleteObject(rb);
        textCenter(dc, VIT_CW / 2, 66, "NO PULSE   -   TIME OF DEATH  " + hhmmss(drec->when),
            RGB(220, 220, 220), fontBold);
    }
    if (!treated && !drec && sev == 1 && (vitTick / 8) % 2 == 0) {    // the alarm
        RECT bar = { 0, 60, VIT_CW, 96 };
        HBRUSH rb = CreateSolidBrush(RGB(200, 20, 30));
        FillRect(dc, &bar, rb);
        DeleteObject(rb);
        textCenter(dc, VIT_CW / 2, 66, "!! CRITICAL  -  NEEDS ATTENTION NOW !!", RGB(255, 255, 120), fontBold);
    }
}

LRESULT CALLBACK VitalsWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        SetTimer(hwnd, 1, 40, NULL);
        return 0;
    case WM_TIMER:
        vitalsTick();
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        HDC mem = CreateCompatibleDC(dc);                     // double buffer: no flicker
        HBITMAP bmp = CreateCompatibleBitmap(dc, VIT_CW, VIT_CH);
        HGDIOBJ old = SelectObject(mem, bmp);
        drawVitals(mem);
        BitBlt(dc, 0, 0, VIT_CW, VIT_CH, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        hVitals = NULL;                                       // only this window closes
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openVitalsWindow(HWND owner, int number) {
    vitNumber = number;
    {
        Node* pn = records.find(number);
        vitPersonId = pn ? pn->data.personId : 0;
    }
    if (hVitals) {                                            // already open: show the new patient
        InvalidateRect(hVitals, NULL, TRUE);
        ShowWindow(hVitals, SW_RESTORE);
        SetForegroundWindow(hVitals);
        return;
    }
    vitHead = 0; vitCount = 0; vitPhase = 0.0; vitTick = 0;    // a clean screen
    RECT r = { 0, 0, VIT_CW, VIT_CH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    hVitals = CreateWindowA("HospitalVitalsWnd", "Live vitals monitor", style | WS_VISIBLE,
        110, 80, r.right - r.left, r.bottom - r.top,
        owner, NULL, GetModuleHandleA(NULL), NULL);
}

// ===== PART 17H: death, and the morgue section (V8) =====
// The rule is one sentence: a patient who reaches the most critical level (severity 1) and then waits
// DEATH_AFTER = 60 more seconds dies. This is the consequence that makes the escalation and the
// priority queue mean something: the queue is a matter of life and death.
// He leaves the queue (the linked list, and so the two queues), a black banner says it on the queue
// line, a low tone plays, the statistics count him, and a DeathRec goes into the morgue vector.
// The outcome is written into his medical history, so his record says how it ended.
// Undo cannot bring him back: the Undo stack only holds patients who were TREATED.

DeathRec* findDeath(int number, int personId) {
    for (int i = (int)morgue.size() - 1; i >= 0; i--)
        if (morgue[i].number == number && morgue[i].personId == personId) return &morgue[i];
    return NULL;
}

string hhmmss(time_t t) {                // -> "19:42:10"
    struct tm tmv;
    bool ok = false;
#ifdef _MSC_VER
    ok = (localtime_s(&tmv, &t) == 0);
#else
    struct tm* tp = localtime(&t);
    if (tp) { tmv = *tp; ok = true; }
#endif
    if (!ok) return string("--:--:--");
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
    return string(buf);
}

void morgueSave() {
    ofstream f("morgue.txt");
    for (int i = 0; i < (int)morgue.size(); i++)
        f << morgue[i].personId << '|' << morgue[i].number << '|' << morgue[i].name << '|'
        << (long long)morgue[i].when << '|' << morgue[i].waited << '\n';
}

void morgueLoad() {
    morgue.clear();
    ifstream f("morgue.txt");
    if (!f) return;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string part;
        DeathRec d;
        getline(ss, part, '|'); d.personId = atoi(part.c_str());
        getline(ss, part, '|'); d.number = atoi(part.c_str());
        getline(ss, d.name, '|');
        getline(ss, part, '|'); d.when = (time_t)atoll(part.c_str());
        getline(ss, part, '|'); d.waited = atol(part.c_str());
        morgue.push_back(d);
    }
}

int killPatientsWaitingTooLong() {
    time_t now = time(NULL);
    vector<int> doomed;                  // collect first, remove after: never edit a list while walking it
    for (Node* n = records.first(); n; n = n->next) {
        const Patient& p = n->data;
        if (p.treated) continue;         // in a bed = safe
        if (p.severity != 1) continue;   // only the most critical level kills
        if (now - p.lastEsc >= DEATH_AFTER) doomed.push_back(p.id);
    }
    for (int i = 0; i < (int)doomed.size(); i++) {
        Node* n = records.find(doomed[i]);
        if (!n) continue;
        Patient p = n->data;             // a copy: the node is about to go
        long waited = (long)(now - p.waitStart);
        Visit* v = currentVisit(p);      // his medical history says how it ended
        if (v) {
            v->treatment = "none (never reached a bed)";
            v->outcome = "DIED after waiting " + mmss(waited) + " in the queue (critical + "
                + to_string(DEATH_AFTER) + "s)";
        }
        DeathRec d;
        d.personId = p.personId;
        d.number = p.id;
        d.name = p.name;
        d.when = now;
        d.waited = waited;
        morgue.push_back(d);
        logEvent("DIED    Number " + to_string(d.number) + " (" + d.name + ") after waiting " + mmss(d.waited));
        if (editingId == p.id) editingId = 0;
        records.remove(p.id);            // out of the queue, the two queues and the lists
    }
    return (int)doomed.size();
}

void updateMorgueButton() {
    if (hMorgueBtn) {
        string s = "Morgue (" + to_string((int)morgue.size()) + ")";
        SetWindowTextA(hMorgueBtn, s.c_str());
    }
}

// ---- the morgue window ----
const int MOR_CW = 800, MOR_CH = 410;

void drawMorgue(HDC dc) {
    RECT all = { 0, 0, MOR_CW, MOR_CH };
    HBRUSH bg = CreateSolidBrush(RGB(236, 238, 242));
    FillRect(dc, &all, bg);
    DeleteObject(bg);
    SetBkMode(dc, TRANSPARENT);

    fillBox(dc, 0, 0, MOR_CW, 66, RGB(52, 58, 66));
    textAt(dc, 16, 8, "Morgue", RGB(240, 240, 240), fontTitle);
    textAt(dc, 16, 40, "patients who did not survive the wait: critical, then 60 more seconds in the queue",
        RGB(175, 185, 195), fontUI);
    string cnt = to_string((int)morgue.size()) + " record(s)";
    textAt(dc, MOR_CW - 150, 22, cnt, RGB(240, 240, 240), fontBold);

    if (morgue.empty()) {
        textCenter(dc, MOR_CW / 2, 190, "Nobody has died. Every patient was treated in time.",
            RGB(80, 92, 102), fontBold);
        textCenter(dc, MOR_CW / 2, 218, "A critical patient who waits 60 more seconds comes here.",
            RGB(120, 132, 142), fontUI);
        return;
    }

    int y = 78;
    textAt(dc, 30, y, "PATIENT", RGB(100, 112, 122), fontSmall);
    textAt(dc, 316, y, "PERMANENT ID", RGB(100, 112, 122), fontSmall);
    textAt(dc, 430, y, "NUMBER", RGB(100, 112, 122), fontSmall);
    textAt(dc, 530, y, "TIME OF DEATH", RGB(100, 112, 122), fontSmall);
    textAt(dc, 670, y, "WAITED", RGB(100, 112, 122), fontSmall);

    int shown = 0;
    for (int i = (int)morgue.size() - 1; i >= 0 && shown < 8; i--, shown++) {   // newest on top
        const DeathRec& d = morgue[i];
        int top = 96 + shown * 36;
        shapeRound(dc, 20, top, MOR_CW - 20, top + 32, 8, RGB(255, 255, 255), RGB(196, 202, 210));
        fillBox(dc, 30, top + 15, 40, top + 17, RGB(60, 66, 74));                // a small cross
        fillBox(dc, 34, top + 11, 36, top + 21, RGB(60, 66, 74));
        string nm = d.name.size() > 26 ? d.name.substr(0, 26) : d.name;
        textAt(dc, 50, top + 9, nm, RGB(40, 44, 50), fontBold);
        textAt(dc, 316, top + 9, "ID " + to_string(d.personId), RGB(90, 100, 110), fontUI);
        textAt(dc, 430, top + 9, "Number " + to_string(d.number), RGB(90, 100, 110), fontUI);
        textAt(dc, 530, top + 9, hhmmss(d.when), RGB(170, 40, 52), fontBold);
        textAt(dc, 670, top + 9, mmss(d.waited), RGB(90, 100, 110), fontUI);
    }
    if ((int)morgue.size() > 8)
        textAt(dc, 30, 96 + 8 * 36 + 4, "+ " + to_string((int)morgue.size() - 8) + " older record(s)",
            RGB(100, 112, 122), fontUI);
}

LRESULT CALLBACK MorgueWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, MOR_CW, MOR_CH);
        HGDIOBJ old = SelectObject(mem, bmp);
        drawMorgue(mem);
        BitBlt(dc, 0, 0, MOR_CW, MOR_CH, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        hMorgue = NULL;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openMorgueWindow(HWND owner) {
    if (hMorgue) {
        InvalidateRect(hMorgue, NULL, TRUE);
        ShowWindow(hMorgue, SW_RESTORE);
        SetForegroundWindow(hMorgue);
        return;
    }
    RECT r = { 0, 0, MOR_CW, MOR_CH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    hMorgue = CreateWindowA("HospitalMorgueWnd", "Morgue", style | WS_VISIBLE,
        140, 60, r.right - r.left, r.bottom - r.top,
        owner, NULL, GetModuleHandleA(NULL), NULL);
}

// ===== PART 17I: the daily report (V10) =====
// One button writes an HTML file next to the program - Daily_Report_YYYY-MM-DD.html - and opens it
// in the browser, so it can be read, printed or shown at the exhibition. The same file is written
// again when the program closes, so the day is never lost. The numbers come from the same data
// structures the screen uses: the linked list, the two queues, the bed arrays and the morgue.

string htmlEsc(const string& s) {
    string o;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '<') o += "&lt;";
        else if (c == '>') o += "&gt;";
        else if (c == '&') o += "&amp;";
        else if (c == '"') o += "&quot;";
        else o += c;
    }
    return o;
}

string cssColor(COLORREF c) {
    char b[16];
    snprintf(b, sizeof(b), "#%02x%02x%02x", GetRValue(c), GetGValue(c), GetBValue(c));
    return string(b);
}

string dateStampFile() {                // "2026-12-16", used in the file name
    time_t t = time(NULL);
    struct tm tmv;
    bool ok = false;
#ifdef _MSC_VER
    ok = (localtime_s(&tmv, &t) == 0);
#else
    struct tm* tp = localtime(&t);
    if (tp) { tmv = *tp; ok = true; }
#endif
    if (!ok) return string("today");
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d", tmv.tm_year + 1900, tmv.tm_mon + 1, tmv.tm_mday);
    return string(buf);
}

// The waiting patients in the real treatment order: the priority queue first, then the FIFO queue.
// Both are copied, so the real queues are never touched by a report or by the display.
void queueOrder(vector<Patient>& out) {
    out.clear();
    priority_queue<Patient, vector<Patient>, Compare> tmpU = urgentQ;
    while (!tmpU.empty()) { out.push_back(tmpU.top()); tmpU.pop(); }
    queue<Patient> tmpN = normalQ;
    while (!tmpN.empty()) { out.push_back(tmpN.front()); tmpN.pop(); }
}

string writeDailyReport(bool openIt) {
    Stats st = computeStats();
    string day = dateStampFile();
    string fname = "Daily_Report_" + day + ".html";
    ofstream f(fname.c_str());
    if (!f) {
        if (openIt) {
            playSound(5);
            statusError("Could not write " + fname + ". Is the folder read-only?");
        }
        return "";
    }

    int registered = 0;
    long sumWaitAll = 0, maxWaitAll = 0;
    string maxWaitWho = "-";
    time_t firstArrival = 0;
    for (Node* n = records.first(); n; n = n->next) {
        registered++;
        long w = n->data.treated ? n->data.waitSeconds : (long)(time(NULL) - n->data.waitStart);
        sumWaitAll += w;
        if (w > maxWaitAll) { maxWaitAll = w; maxWaitWho = n->data.name; }
        if (firstArrival == 0 || n->data.waitStart < firstArrival) firstArrival = n->data.waitStart;
    }
    long hours = firstArrival ? (long)((time(NULL) - firstArrival) / 3600) + 1 : 1;
    int bedsTotal = 0, bedsUsedNow = 0;
    for (int d = 0; d < NDEPT; d++) { bedsTotal += depts[d].capacity; bedsUsedNow += usedBeds(d); }
    vector<Patient> order;
    queueOrder(order);

    char pretty[64] = "";
    {
        time_t t = time(NULL);
        struct tm tmv;
        bool ok = false;
#ifdef _MSC_VER
        ok = (localtime_s(&tmv, &t) == 0);
#else
        struct tm* tp = localtime(&t);
        if (tp) { tmv = *tp; ok = true; }
#endif
        if (ok) strftime(pretty, sizeof(pretty), "%A %d %B %Y", &tmv);
    }

    ostringstream o;
    o << "<!DOCTYPE html>\n<html><head><meta charset=\"utf-8\">\n";
    o << "<title>Hospital Emergency Department - daily report " << day << "</title>\n";
    o << "<style>\n"
        "body{font-family:Segoe UI,Arial,sans-serif;margin:0;background:#eef6f4;color:#12262a;}\n"
        ".wrap{max-width:1020px;margin:0 auto;padding:30px 26px 60px;}\n"
        "h1{font-size:25px;margin:0 0 6px;color:#00695c;}\n"
        ".sub{color:#5c6f73;font-size:13px;margin-bottom:22px;}\n"
        ".kpi{display:flex;flex-wrap:wrap;gap:12px;margin:16px 0 8px;}\n"
        ".card{flex:1 1 150px;background:#fff;border:1px solid #cfe3de;border-radius:10px;padding:14px 16px;}\n"
        ".card b{display:block;font-size:25px;color:#00695c;line-height:1.1;}\n"
        ".card span{font-size:12px;color:#5c6f73;}\n"
        "h2{font-size:15px;margin:28px 0 8px;color:#00695c;border-bottom:2px solid #cfe3de;padding-bottom:6px;}\n"
        "table{width:100%;border-collapse:collapse;background:#fff;font-size:13px;}\n"
        "th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #e3eeeb;}\n"
        "th{background:#f3faf8;color:#3d5b56;font-size:11px;text-transform:uppercase;letter-spacing:.05em;}\n"
        "tr:nth-child(even) td{background:#fafdfc;}\n"
        ".sev{display:inline-block;padding:2px 9px;border-radius:9px;font-size:11px;font-weight:bold;color:#fff;}\n"
        ".empty{color:#7d8f93;font-style:italic;padding:10px 0;}\n"
        ".foot{margin-top:36px;font-size:11px;color:#7d8f93;border-top:1px solid #cfe3de;padding-top:12px;}\n"
        "</style></head><body><div class=\"wrap\">\n";

    o << "<h1>Hospital Emergency Department &mdash; Daily Report</h1>\n";
    o << "<div class=\"sub\">" << pretty << " &nbsp;&middot;&nbsp; generated at " << stampNow()
      << " &nbsp;&middot;&nbsp; signed in as " << (currentRole.empty() ? string("(not signed in)") : currentRole)
      << "</div>\n";

    o << "<div class=\"kpi\">\n";
    o << "<div class=\"card\"><b>" << registered << "</b><span>patients registered</span></div>\n";
    o << "<div class=\"card\"><b>" << st.waiting << "</b><span>waiting now</span></div>\n";
    o << "<div class=\"card\"><b>" << st.treated << "</b><span>treated</span></div>\n";
    o << "<div class=\"card\"><b>" << (int)morgue.size() << "</b><span>died in the queue</span></div>\n";
    o << "<div class=\"card\"><b>" << (registered ? mmss(sumWaitAll / registered) : string("-"))
      << "</b><span>average wait</span></div>\n";
    o << "<div class=\"card\"><b>" << (registered ? mmss(maxWaitAll) : string("-"))
      << "</b><span>longest wait (" << htmlEsc(maxWaitWho) << ")</span></div>\n";
    o << "<div class=\"card\"><b>" << (st.treated / hours) << "</b><span>treated per hour</span></div>\n";
    o << "</div>\n";

    o << "<h2>Beds and departments</h2>\n<table>\n<tr><th>Department</th><th>Beds</th><th>In use</th><th>Free</th><th>Occupancy</th></tr>\n";
    for (int d = 0; d < NDEPT; d++) {
        int u = usedBeds(d);
        int pct = depts[d].capacity ? u * 100 / depts[d].capacity : 0;
        o << "<tr><td>" << depts[d].name << "</td><td>" << depts[d].capacity << "</td><td>" << u
          << "</td><td>" << (depts[d].capacity - u) << "</td><td>" << pct << "%</td></tr>\n";
    }
    o << "<tr><td><b>Total</b></td><td><b>" << bedsTotal << "</b></td><td><b>" << bedsUsedNow
      << "</b></td><td><b>" << (bedsTotal - bedsUsedNow) << "</b></td><td></td></tr>\n</table>\n";

    o << "<h2>Waiting now, in treatment order (" << (int)order.size() << ")</h2>\n";
    if (order.empty()) o << "<div class=\"empty\">Nobody is waiting.</div>\n";
    else {
        o << "<table>\n<tr><th>#</th><th>Number</th><th>Patient</th><th>Age</th><th>Severity</th><th>Waiting</th></tr>\n";
        for (int i = 0; i < (int)order.size(); i++) {
            const Patient& p = order[i];
            long w = (long)(time(NULL) - p.waitStart);
            o << "<tr><td>" << (i + 1) << "</td><td>" << p.id << "</td><td>" << htmlEsc(p.name)
              << "</td><td>" << p.age << "</td><td><span class=\"sev\" style=\"background:"
              << cssColor(severityColor(p.severity)) << "\">" << severityName(p.severity)
              << "</span></td><td>" << mmss(w) << "</td></tr>\n";
        }
        o << "</table>\n";
    }

    o << "<h2>Patients treated today (" << st.treated << ")</h2>\n";
    if (st.treated == 0) o << "<div class=\"empty\">Nobody has been treated yet.</div>\n";
    else {
        o << "<table>\n<tr><th>Number</th><th>Patient</th><th>Severity</th><th>Waited</th><th>Outcome</th></tr>\n";
        for (Node* n = records.first(); n; n = n->next) {
            if (!n->data.treated) continue;
            const Patient& p = n->data;
            Visit* v = currentVisit(p);
            string outcome = (v && !v->outcome.empty()) ? v->outcome : string("treated");
            o << "<tr><td>" << p.id << "</td><td>" << htmlEsc(p.name) << "</td><td>"
              << severityName(p.severity) << "</td><td>" << mmss(p.waitSeconds) << "</td><td>"
              << htmlEsc(outcome) << "</td></tr>\n";
        }
        o << "</table>\n";
    }

    o << "<h2>Morgue (" << (int)morgue.size() << ")</h2>\n";
    if (morgue.empty()) o << "<div class=\"empty\">Nobody died waiting.</div>\n";
    else {
        o << "<table>\n<tr><th>Patient</th><th>Number</th><th>Permanent ID</th><th>Time of death</th><th>Waited</th></tr>\n";
        for (int i = (int)morgue.size() - 1; i >= 0; i--) {
            const DeathRec& d = morgue[i];
            o << "<tr><td>" << htmlEsc(d.name) << "</td><td>" << d.number << "</td><td>" << d.personId
              << "</td><td>" << hhmmss(d.when) << "</td><td>" << mmss(d.waited) << "</td></tr>\n";
        }
        o << "</table>\n";
    }

    o << "<div class=\"foot\">Written by the Hospital Emergency Queue system. The queue is a priority "
        "queue (severity 1-3) plus a FIFO queue (severity 4-5); every visit is a node in a linked list, "
        "every treatment can be undone from a stack, and every person keeps a permanent ID in a hash table.</div>\n";
    o << "</div></body></html>\n";

    f << o.str();
    f.close();

    logEvent("REPORT  " + fname);
    if (openIt) {
        char full[MAX_PATH] = { 0 };
        if (GetFullPathNameA(fname.c_str(), MAX_PATH, full, NULL) == 0) { strncpy(full, fname.c_str(), MAX_PATH - 1); }
        playSound(7);
        statusOk(string("Daily report written: ") + full + "  (it opens in the browser)");
        ShellExecuteA(NULL, "open", full, NULL, NULL, SW_SHOWNORMAL);
    }
    return fname;
}

void onDailyReport() { writeDailyReport(true); }

// ===== PART 17J: the staff sign-in screen (V10) =====
// A window of its own, before the main window appears. Two accounts are built in, and the
// administrator is the only one who may clear the whole day, so the sign-in protects something
// real instead of being a decoration. Everything is one table, easy to change.
struct Account { const char* user; const char* pass; const char* role; const char* title; };
static const Account accounts[2] = {
    { "doctor", "1234",  "Doctor",        "Dr. Emergency" },
    { "admin",  "admin", "Administrator", "System administrator" }
};

const int LOGIN_W = 560, LOGIN_H = 470;
HWND hLogin = NULL, hLoginUser = NULL, hLoginPass = NULL, hLoginMsg = NULL;
HWND hLoginHint = NULL;
int loginTries = 0;
bool loginMsgError = false;

string trimStr(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool sameNoCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        char x = a[i], y = b[i];
        if (x >= 'A' && x <= 'Z') x = (char)(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = (char)(y - 'A' + 'a');
        if (x != y) return false;
    }
    return true;
}

void setLoginMsg(const string& s, bool isError) {
    loginMsgError = isError;
    if (hLoginMsg) SetWindowTextA(hLoginMsg, s.c_str());
    if (hLogin) InvalidateRect(hLoginMsg, NULL, TRUE);
}

void drawLogin(HDC dc) {
    fillBox(dc, 0, 0, LOGIN_W, LOGIN_H, RGB(232, 248, 245));
    fillBox(dc, 0, 0, LOGIN_W, 96, RGB(0, 121, 107));
    // white circle + red cross, the same mark as the main window
    HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
    HBRUSH red = CreateSolidBrush(RGB(214, 40, 57));
    HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
    HGDIOBJ ob = SelectObject(dc, white);
    Ellipse(dc, 26, 20, 82, 76);
    SelectObject(dc, red);
    Rectangle(dc, 50, 28, 58, 68);
    Rectangle(dc, 38, 44, 70, 52);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(white); DeleteObject(red);
    SetBkMode(dc, TRANSPARENT);
    textAt(dc, 96, 22, "Hospital Emergency Queue", RGB(255, 255, 255), fontTitle);
    textAt(dc, 98, 56, "Staff sign-in - the department opens after this screen", RGB(200, 240, 234), fontUI);
}

void doLogin() {
    char ub[128] = { 0 }, pb[128] = { 0 };
    if (hLoginUser) GetWindowTextA(hLoginUser, ub, 128);
    if (hLoginPass) GetWindowTextA(hLoginPass, pb, 128);
    string user = trimStr(ub), pass = pb;
    if (user.empty() || pass.empty()) {
        setLoginMsg("Type the username and the password.", true);
        playSound(5);
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (sameNoCase(user, accounts[i].user) && pass == accounts[i].pass) {
            currentUser = accounts[i].user;
            currentRole = accounts[i].role;
            prevUser = ""; prevRole = "";
            loginTries = 0;
            logEvent(string("LOGIN   ") + accounts[i].role);
            HWND old = hLogin;
            hLogin = NULL;
            if (old) DestroyWindow(old);
            if (hMainWnd) {
                string title = string("Hospital Emergency Queue  -  signed in: ") + accounts[i].title;
                SetWindowTextA(hMainWnd, title.c_str());
                ShowWindow(hMainWnd, SW_SHOW);
                SetForegroundWindow(hMainWnd);
            }
            playSound(7);
            statusOk(string("Signed in as ") + accounts[i].role + ". The department is ready.");
            return;
        }
    }
    loginTries++;
    playSound(5);
    if (loginTries >= 3)
        setLoginMsg("Wrong username or password. The demo accounts are doctor / 1234 and admin / admin.", true);
    else
        setLoginMsg("Wrong username or password. Attempt " + to_string(loginTries) + ".", true);
    if (hLoginPass) { SetWindowTextA(hLoginPass, ""); SetFocus(hLoginPass); }
}

void cancelLogin() {
    if (!prevUser.empty()) {            // this was a log out: go back in with the session that was open
        currentUser = prevUser; currentRole = prevRole;
        prevUser = ""; prevRole = "";
        HWND old = hLogin; hLogin = NULL;
        if (old) DestroyWindow(old);
        if (hMainWnd) { ShowWindow(hMainWnd, SW_SHOW); SetForegroundWindow(hMainWnd); }
        statusInfo("Still signed in as " + currentRole + ".");
        return;
    }
    HWND old = hLogin; hLogin = NULL;
    if (old) DestroyWindow(old);
    PostQuitMessage(0);                 // nothing is signed in: the program closes
}

WNDPROC oldLoginEditProc = NULL;
LRESULT CALLBACK LoginEditProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_KEYDOWN) {
        if (wp == VK_RETURN) { PostMessageA(hLogin, WM_COMMAND, MAKEWPARAM(ID_LOGIN_OK, BN_CLICKED), 0); return 0; }
        if (wp == VK_TAB) { SetFocus(hwnd == hLoginUser ? hLoginPass : hLoginUser); return 0; }
        if (wp == VK_ESCAPE) { PostMessageA(hLogin, WM_COMMAND, MAKEWPARAM(ID_LOGIN_CANCEL, BN_CLICKED), 0); return 0; }
    }
    return CallWindowProcA(oldLoginEditProc, hwnd, msg, wp, lp);
}

LRESULT CALLBACK LoginWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        make("STATIC", "Username", 0, 46, 150, 120, 22, hwnd, 0);
        make("STATIC", "Password", 0, 292, 150, 120, 22, hwnd, 0);
        hLoginUser = make("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 44, 176, 210, 32, hwnd, ID_LOGIN_USER);
        hLoginPass = make("EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 290, 176, 210, 32, hwnd, ID_LOGIN_PASS);
        make("BUTTON", "Sign in", BS_DEFPUSHBUTTON, 44, 228, 160, 40, hwnd, ID_LOGIN_OK);
        make("BUTTON", "Exit", BS_PUSHBUTTON, 216, 228, 110, 40, hwnd, ID_LOGIN_CANCEL);
        hLoginMsg = make("STATIC", "", SS_LEFT, 44, 284, 470, 44, hwnd, 0);
        hLoginHint = make("STATIC",
            "Demo accounts:\r\n    doctor / 1234    (Doctor - every clinical action)\r\n    admin / admin   (Administrator - also clears the whole day)",
            SS_LEFT, 44, 340, 470, 66, hwnd, 0);
        oldLoginEditProc = (WNDPROC)SetWindowLongPtrA(hLoginUser, GWLP_WNDPROC, (LONG_PTR)LoginEditProc);
        SetWindowLongPtrA(hLoginPass, GWLP_WNDPROC, (LONG_PTR)LoginEditProc);
        setLoginMsg("Type the username and the password, then press Enter.", false);
        SetFocus(hLoginUser);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        drawLogin(dc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;                        // the background is painted in WM_PAINT
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        static HBRUSH lb = NULL;
        if (!lb) lb = CreateSolidBrush(RGB(232, 248, 245));
        SetBkColor(dc, RGB(232, 248, 245));
        if ((HWND)lp == hLoginMsg) {
            SetTextColor(dc, loginMsgError ? RGB(170, 20, 40) : RGB(0, 90, 82));
            return (LRESULT)lb;
        }
        if ((HWND)lp == hLoginHint) {
            SetTextColor(dc, RGB(110, 125, 128));
            return (LRESULT)lb;
        }
        SetTextColor(dc, RGB(0, 90, 82));
        return (LRESULT)lb;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_LOGIN_OK:     doLogin(); break;
        case ID_LOGIN_CANCEL: cancelLogin(); break;
        }
        return 0;
    case WM_CLOSE:
        cancelLogin();
        return 0;
    case WM_DESTROY:
        hLogin = NULL;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openLoginWindow() {
    if (hLogin) {
        ShowWindow(hLogin, SW_RESTORE);
        SetForegroundWindow(hLogin);
        return;
    }
    RECT r = { 0, 0, LOGIN_W, LOGIN_H };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRect(&r, style, FALSE);
    int w = r.right - r.left, h = r.bottom - r.top;
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    hLogin = CreateWindowA("HospitalLoginWnd", "Hospital Emergency Queue - sign in",
        style | WS_VISIBLE, (sw - w) / 2, (sh - h) / 3, w, h,
        NULL, NULL, GetModuleHandleA(NULL), NULL);
    if (hLogin) {
        SetForegroundWindow(hLogin);
        if (hLoginUser) SetFocus(hLoginUser);
        return;
    }
    // last resort: if Windows refused the window, the department still opens instead of hiding
    currentUser = "doctor";
    currentRole = "Doctor";
    logEvent("WARN    the sign-in window could not be created, opening as Doctor");
    if (hMainWnd) { ShowWindow(hMainWnd, SW_SHOW); SetForegroundWindow(hMainWnd); }
}

void doLogout(HWND hwnd) {
    if (currentUser.empty()) return;
    saveAll();
    logEvent("LOGOUT  " + currentRole);
    prevUser = currentUser;
    prevRole = currentRole;
    currentUser = "";
    currentRole = "";
    if (simOn) { simOn = false; SetWindowTextA(hSimBtn, "Simulation: OFF"); }   // nothing runs behind a sign-in
    ShowWindow(hwnd, SW_HIDE);
    openLoginWindow();
}

// ===== PART 17K: the welcome screen (V10) =====
// Three seconds at start-up, on a window of its own: it says what the program is before the
// department opens. Click anywhere (or press a key) to skip it.
const int SPL_W = 780, SPL_H = 450;
HWND hSplash = NULL;
int splashTicks = 0;
const int SPLASH_TICKS = 78;            // 78 x 40 ms = about 3 seconds

void drawSplash(HDC dc) {
    for (int y = 0; y < SPL_H; y += 4) {
        int t = y * 100 / SPL_H;
        fillBox(dc, 0, y, SPL_W, y + 4, blend(RGB(0, 137, 123), RGB(0, 52, 48), t));
    }
    int cx = SPL_W / 2;
    HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
    HBRUSH red = CreateSolidBrush(RGB(214, 40, 57));
    HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
    HGDIOBJ ob = SelectObject(dc, white);
    Ellipse(dc, cx - 46, 40, cx + 46, 132);
    SelectObject(dc, red);
    Rectangle(dc, cx - 8, 56, cx + 8, 116);
    Rectangle(dc, cx - 30, 78, cx + 30, 94);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(white); DeleteObject(red);

    SetBkMode(dc, TRANSPARENT);
    textCenter(dc, cx, 152, "HOSPITAL EMERGENCY QUEUE", RGB(255, 255, 255), fontBig);
    textCenter(dc, cx, 204, "Emergency Department Management System", RGB(200, 240, 234), fontTitle);
    textCenter(dc, cx, 248, "priority queue   |   FIFO queue   |   linked list   |   stack   |   hash table   |   graph + Dijkstra",
        RGB(168, 224, 216), fontUI);
    textCenter(dc, cx, 272, "live queue   .   beds and departments   .   vitals monitor   .   ambulance routing",
        RGB(168, 224, 216), fontUI);
    textCenter(dc, cx, 294, "voice call-out   .   daily report   .   public display",
        RGB(168, 224, 216), fontUI);

    int bw = 440, bl = cx - bw / 2, bt = 330;
    shapeRound(dc, bl, bt, bl + bw, bt + 14, 7, RGB(0, 62, 57), RGB(0, 62, 57));
    int pct = splashTicks * 100 / SPLASH_TICKS;
    if (pct > 100) pct = 100;
    if (pct > 1)
        shapeRound(dc, bl + 2, bt + 2, bl + 2 + (bw - 4) * pct / 100, bt + 12, 5, RGB(126, 236, 205), RGB(126, 236, 205));
    textCenter(dc, cx, 356, "starting the department...", RGB(186, 236, 227), fontSmall);
    textCenter(dc, cx, 408, "click anywhere to continue", RGB(126, 190, 182), fontSmall);
}

LRESULT CALLBACK SplashWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        SetTimer(hwnd, 1, 40, NULL);
        return 0;
    case WM_TIMER:
        splashTicks++;
        InvalidateRect(hwnd, NULL, FALSE);
        if (splashTicks >= SPLASH_TICKS) {
            KillTimer(hwnd, 1);
            DestroyWindow(hwnd);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, SPL_W, SPL_H);
        HGDIOBJ old = SelectObject(mem, bmp);
        drawSplash(mem);
        BitBlt(dc, 0, 0, SPL_W, SPL_H, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
    case WM_KEYDOWN:
        KillTimer(hwnd, 1);
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        hSplash = NULL;
        openLoginWindow();              // the welcome screen is over: the sign-in comes next
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openSplash() {
    RECT r = { 0, 0, SPL_W, SPL_H };
    DWORD style = WS_POPUP;
    AdjustWindowRect(&r, style, FALSE);
    int w = r.right - r.left, h = r.bottom - r.top;
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    hSplash = CreateWindowA("HospitalSplashWnd", "Hospital Emergency Queue",
        style | WS_VISIBLE, (sw - w) / 2, (sh - h) / 2, w, h,
        NULL, NULL, GetModuleHandleA(NULL), NULL);
    if (!hSplash) openLoginWindow();
}

// ===== PART 17L: the public display (V10) =====
// The board that hangs in a real emergency department, on a second screen or a projector: the
// number that is being served now, in very large type, and the next five in the real treatment
// order. It reads the same two queues the main window reads, so it can never disagree with them.
const int DISP_W = 1200, DISP_H = 720;
HFONT fontDispHuge = NULL, fontDispBig = NULL, fontDispTitle = NULL, fontDispRow = NULL;

void drawDisplay(HDC dc) {
    fillBox(dc, 0, 0, DISP_W, DISP_H, RGB(9, 24, 30));
    fillBox(dc, 0, 0, DISP_W, 78, RGB(0, 96, 88));
    SetBkMode(dc, TRANSPARENT);
    textAt(dc, 32, 12, "EMERGENCY DEPARTMENT", RGB(255, 255, 255), fontDispTitle);
    textAt(dc, 34, 46, "queue call board", RGB(170, 225, 216), fontUI);
    string clk = headerClock + "     " + headerDate;
    textAt(dc, DISP_W - 400, 22, clk, RGB(255, 255, 255), fontTitle);

    textAt(dc, 32, 92, "NOW SERVING", RGB(126, 236, 205), fontDispTitle);
    shapeRound(dc, 30, 128, DISP_W - 30, 302, 18, RGB(16, 42, 50), RGB(0, 150, 136));
    if (currentServingNumber == 0) {
        textCenter(dc, DISP_W / 2, 196, "No patient has been called yet", RGB(140, 180, 176), fontDispBig);
    }
    else {
        string num = to_string(currentServingNumber);
        textAt(dc, 66, 134, num, RGB(126, 236, 205), fontDispHuge);
        textAt(dc, 360, 156, currentServingName, RGB(255, 255, 255), fontDispBig);
        textAt(dc, 362, 236, "please go to  " + currentServingDept, RGB(170, 225, 216), fontDispTitle);
    }

    textAt(dc, 32, 318, "NEXT IN LINE", RGB(126, 236, 205), fontDispTitle);
    vector<Patient> order;
    queueOrder(order);
    if (order.empty()) {
        textAt(dc, 34, 366, "Nobody is waiting.", RGB(140, 180, 176), fontDispTitle);
    }
    for (int i = 0; i < (int)order.size() && i < 5; i++) {
        int top = 356 + i * 62;
        shapeRound(dc, 30, top, DISP_W - 30, top + 54, 10, RGB(16, 42, 50), RGB(28, 66, 76));
        textAt(dc, 56, top + 6, to_string(order[i].id), RGB(255, 255, 255), fontDispRow);
        textAt(dc, 210, top + 12, order[i].name, RGB(232, 244, 243), fontDispTitle);
        // the severity chip, in the same colours as the main window
        int chipL = DISP_W - 290;
        shapeRound(dc, chipL, top + 13, chipL + 240, top + 41, 8, severityColor(order[i].severity), severityColor(order[i].severity));
        textCenter(dc, chipL + 120, top + 15, severityName(order[i].severity),
            severityText(order[i].severity), fontBold);
        string w = "waiting " + mmss((long)(time(NULL) - order[i].waitStart));
        textAt(dc, chipL - 190, top + 16, w, RGB(150, 195, 190), fontUI);
    }

    int bedsTotal = 0, bedsUsedNow = 0;
    for (int d = 0; d < NDEPT; d++) { bedsTotal += depts[d].capacity; bedsUsedNow += usedBeds(d); }
    string foot = "Waiting: " + to_string((int)order.size())
        + "        Beds free: " + to_string(bedsTotal - bedsUsedNow) + " / " + to_string(bedsTotal)
        + "        Treated today: " + to_string(computeStats().treated);
    textAt(dc, 32, DISP_H - 42, foot, RGB(150, 195, 190), fontTitle);
}

LRESULT CALLBACK DisplayWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        fontDispHuge = CreateFontA(-132, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontDispBig = CreateFontA(-54, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontDispTitle = CreateFontA(-28, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontDispRow = CreateFontA(-42, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        SetTimer(hwnd, 1, 500, NULL);
        return 0;
    case WM_TIMER:
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, DISP_W, DISP_H);
        HGDIOBJ old = SelectObject(mem, bmp);
        drawDisplay(mem);
        BitBlt(dc, 0, 0, DISP_W, DISP_H, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) { DestroyWindow(hwnd); return 0; }
        break;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        if (fontDispHuge) { DeleteObject(fontDispHuge); fontDispHuge = NULL; }
        if (fontDispBig) { DeleteObject(fontDispBig); fontDispBig = NULL; }
        if (fontDispTitle) { DeleteObject(fontDispTitle); fontDispTitle = NULL; }
        if (fontDispRow) { DeleteObject(fontDispRow); fontDispRow = NULL; }
        hDisplay = NULL;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

void openDisplayWindow(HWND owner) {
    if (hDisplay) {
        ShowWindow(hDisplay, SW_RESTORE);
        SetForegroundWindow(hDisplay);
        InvalidateRect(hDisplay, NULL, TRUE);
        return;
    }
    RECT r = { 0, 0, DISP_W, DISP_H };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    int w = r.right - r.left, h = r.bottom - r.top;
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    int x = (sw - w) / 2; if (x < 0) x = 0;
    int y = (sh - h) / 2; if (y < 0) y = 0;
    hDisplay = CreateWindowA("HospitalDisplayWnd", "Public display - queue call board",
        style | WS_VISIBLE, x, y, w, h, NULL, NULL, GetModuleHandleA(NULL), NULL);
    if (hDisplay) SetForegroundWindow(hDisplay);
}

// ===== PART 18: painting (header, legend, colored list rows) =====

void drawHeaderContent(HDC dc, RECT client) {
    bool alarm = (criticalWaiting > 0);
    int pulse = pulsePct();
    COLORREF barColor = alarm ? blend(RGB(0, 150, 136), RGB(214, 40, 57), pulse) : RGB(0, 150, 136);
    RECT bar = { 0, 0, client.right, 64 };
    HBRUSH teal = CreateSolidBrush(barColor);
    FillRect(dc, &bar, teal);
    DeleteObject(teal);

    // moving shine band (animation)
    int shineX = (animTick * 12) % (client.right + 300) - 150;
    for (int i = 0; i < 6; i++) {
        RECT sh = { shineX + i * 10, 0, shineX + i * 10 + 10, 64 };
        HBRUSH sb = CreateSolidBrush(blend(barColor, RGB(255, 255, 255), 6 + (i < 3 ? i : 5 - i) * 6));
        FillRect(dc, &sh, sb);
        DeleteObject(sb);
    }

    // ECG heartbeat line that scrolls across the header (animation)
    HPEN ecg = CreatePen(PS_SOLID, 2, blend(barColor, RGB(255, 255, 255), 70));
    HGDIOBJ oldEcgPen = SelectObject(dc, ecg);
    int baseY = 52, startX = 640;
    int off = (animTick * 5) % 120;
    bool first = true;
    for (int x = startX; x < client.right - 10; x += 2) {
        int k = ((x - startX + off) % 120);
        int y = baseY;
        if (k > 40 && k < 46) y = baseY - 3;
        else if (k >= 46 && k < 50) y = baseY + 6;
        else if (k >= 50 && k < 55) y = baseY - 26;
        else if (k >= 55 && k < 60) y = baseY + 8;
        else if (k >= 60 && k < 66) y = baseY - 2;
        if (first) { MoveToEx(dc, x, y, NULL); first = false; }
        else LineTo(dc, x, y);
    }
    SelectObject(dc, oldEcgPen);
    DeleteObject(ecg);


    // ambulance drives across the header when a critical patient is added (animation)
    if (ambulanceX > -500) {
        int ax = ambulanceX, ay = 14;
        HGDIOBJ pen0 = SelectObject(dc, GetStockObject(NULL_PEN));
        HBRUSH body = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH cab = CreateSolidBrush(RGB(235, 235, 235));
        HBRUSH redB = CreateSolidBrush(RGB(214, 40, 57));
        HBRUSH dark = CreateSolidBrush(RGB(40, 40, 40));
        bool flip = (animTick / 3) % 2 == 0;
        HBRUSH l1 = CreateSolidBrush(flip ? RGB(255, 40, 40) : RGB(40, 120, 255));
        HBRUSH glass = CreateSolidBrush(RGB(120, 190, 240));
        for (int i = 1; i <= 3; i++) {                    // speed lines behind it
            RECT sl = { ax - 14 - i * 14, ay + 10 + i * 6, ax - 4 - i * 14, ay + 12 + i * 6 };
            FillRect(dc, &sl, body);
        }
        HGDIOBJ ob = SelectObject(dc, body);
        Rectangle(dc, ax, ay, ax + 62, ay + 32);          // box
        SelectObject(dc, cab);
        Rectangle(dc, ax + 62, ay + 10, ax + 86, ay + 32);   // cab
        SelectObject(dc, glass);
        Rectangle(dc, ax + 68, ay + 14, ax + 82, ay + 22);
        SelectObject(dc, redB);
        Rectangle(dc, ax + 27, ay + 6, ax + 35, ay + 26);    // cross
        Rectangle(dc, ax + 21, ay + 12, ax + 41, ay + 20);
        Rectangle(dc, ax, ay + 28, ax + 86, ay + 32);        // red stripe
        SelectObject(dc, l1);
        Rectangle(dc, ax + 24, ay - 6, ax + 38, ay);         // flashing light
        SelectObject(dc, dark);
        Ellipse(dc, ax + 8, ay + 24, ax + 24, ay + 40);      // wheels
        Ellipse(dc, ax + 62, ay + 24, ax + 78, ay + 40);
        SelectObject(dc, ob);
        SelectObject(dc, pen0);
        DeleteObject(body); DeleteObject(cab); DeleteObject(redB);
        DeleteObject(dark); DeleteObject(l1); DeleteObject(glass);
    }

    // white circle with a red cross (cross beats like a heart)
    int grow = alarm ? pulse / 12 : (pulse / 25);
    HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
    HBRUSH red = CreateSolidBrush(RGB(214, 40, 57));
    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    HGDIOBJ oldBr = SelectObject(dc, white);
    Ellipse(dc, 18 - grow, 8 - grow, 64 + grow, 54 + grow);
    SelectObject(dc, red);
    Rectangle(dc, 38, 16 - grow / 2, 46, 46 + grow / 2);
    Rectangle(dc, 26 - grow / 2, 28, 58 + grow / 2, 36);
    SelectObject(dc, oldBr);
    SelectObject(dc, oldPen);
    DeleteObject(white);
    DeleteObject(red);

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    HGDIOBJ oldF = SelectObject(dc, fontTitle);
    TextOutA(dc, 78, 8, "Hospital Emergency Department", 29);
    SelectObject(dc, fontUI);
    const char* sub = "Most dangerous first. Rank #1 is treated next. Waiting too long makes a case more urgent.";
    TextOutA(dc, 80, 40, sub, (int)strlen(sub));
    if (alarm && (animTick / 8) % 2 == 0) {              // blinking alarm banner
        SelectObject(dc, fontBold);
        string a = "!! CRITICAL PATIENT WAITING: " + to_string(criticalWaiting) + " !!";
        SetTextColor(dc, RGB(255, 255, 0));
        TextOutA(dc, 520, 14, a.c_str(), (int)a.size());
    }

    // V9: the live clock, on its own small panel in the corner so the ECG never runs through it
    {
        int bw = 180, bh = 46;
        int bl = client.right - bw - 12, bt = 6;
        HBRUSH cb = CreateSolidBrush(blend(barColor, RGB(0, 0, 0), 34));
        HPEN cp = CreatePen(PS_SOLID, 1, blend(barColor, RGB(255, 255, 255), 30));
        HGDIOBJ ob2 = SelectObject(dc, cb);
        HGDIOBJ op2 = SelectObject(dc, cp);
        RoundRect(dc, bl, bt, bl + bw, bt + bh, 10, 10);
        SelectObject(dc, ob2);
        SelectObject(dc, op2);
        DeleteObject(cb);
        DeleteObject(cp);
        SIZE sz;
        SetTextColor(dc, RGB(255, 255, 255));
        SelectObject(dc, fontTitle);
        GetTextExtentPoint32A(dc, headerClock.c_str(), (int)headerClock.size(), &sz);
        TextOutA(dc, bl + (bw - sz.cx) / 2, bt, headerClock.c_str(), (int)headerClock.size());
        SetTextColor(dc, RGB(206, 240, 235));
        SelectObject(dc, fontUI);
        GetTextExtentPoint32A(dc, headerDate.c_str(), (int)headerDate.size(), &sz);
        TextOutA(dc, bl + (bw - sz.cx) / 2, bt + 28, headerDate.c_str(), (int)headerDate.size());
    }
    SelectObject(dc, oldF);
}

void drawHeader(HDC dc, RECT client) {                   // double-buffered so it never flickers
    int w = client.right, h = 64;
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, w, h);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    drawHeaderContent(mem, client);
    BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

void drawLegend(HDC dc) {
    int x = 20;
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ oldF = SelectObject(dc, fontBold);
    for (int s = 1; s <= 5; s++) {
        RECT r = { x, 74, x + 184, 100 };
        HBRUSH b = CreateSolidBrush(severityColor(s));
        FillRect(dc, &r, b);
        DeleteObject(b);
        SetTextColor(dc, severityText(s));
        string txt = to_string(s) + " " + severityName(s);
        DrawTextA(dc, txt.c_str(), -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        x += 190;
    }
    SelectObject(dc, oldF);
}

void drawListItem(DRAWITEMSTRUCT* d) {
    if (d->itemID == (UINT)-1) return;
    char text[512];
    SendMessageA(d->hwndItem, LB_GETTEXT, d->itemID, (LPARAM)text);
    int sev = (int)(d->itemData & 0xFF);              // 0 = treated (gray)
    int rowId = (int)(d->itemData >> 8);
    COLORREF bg = severityColor(sev);
    if (sev == 1) bg = blend(RGB(214, 40, 57), RGB(255, 120, 130), pulsePct());     // critical rows pulse
    if (rowId == newPatientId && newFlashTicks > 0) {                                 // new / changed row flashes
        if ((newFlashTicks / 3) % 2 == 0) bg = blend(bg, RGB(255, 255, 255), 75);
    }
    COLORREF fg = (sev == 0) ? RGB(120, 120, 120) : severityText(sev);

    HBRUSH b = CreateSolidBrush(bg);
    FillRect(d->hDC, &d->rcItem, b);
    DeleteObject(b);

    RECT edge = d->rcItem;                            // white line between rows
    edge.top = edge.bottom - 2;
    FillRect(d->hDC, &edge, (HBRUSH)GetStockObject(WHITE_BRUSH));

    if (d->itemState & ODS_SELECTED) {
        HPEN pen = CreatePen(PS_SOLID, 3, RGB(40, 40, 40));
        HGDIOBJ op = SelectObject(d->hDC, pen);
        HGDIOBJ ob = SelectObject(d->hDC, GetStockObject(NULL_BRUSH));
        Rectangle(d->hDC, d->rcItem.left + 1, d->rcItem.top + 1, d->rcItem.right - 1, d->rcItem.bottom - 1);
        SelectObject(d->hDC, ob);
        SelectObject(d->hDC, op);
        DeleteObject(pen);
    }
    SetBkMode(d->hDC, TRANSPARENT);
    SetTextColor(d->hDC, fg);
    HGDIOBJ oldF = SelectObject(d->hDC, fontUI);
    RECT tr = d->rcItem;
    tr.left += 10;
    DrawTextA(d->hDC, text, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(d->hDC, oldF);
}

// ===== PART 19: WndProc (events) =====
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        fontUI = CreateFontA(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontBold = CreateFontA(-16, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontTitle = CreateFontA(-26, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        fontBig = CreateFontA(-40, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        bgBrush = CreateSolidBrush(bgColor);
        statusBrush = CreateSolidBrush(statusColor);

        make("STATIC", "Name:", 0, 20, 114, 50, 24, hwnd, 0);
        hName = make("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 70, 110, 150, 28, hwnd, ID_NAME);
        make("STATIC", "Age:", 0, 232, 114, 35, 24, hwnd, 0);
        hAge = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 268, 110, 55, 28, hwnd, ID_AGE);
        make("STATIC", "Severity:", 0, 335, 114, 65, 24, hwnd, 0);
        hSev = make("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL, 402, 110, 290, 200, hwnd, ID_SEV);
        const char* levels[5] = {
            "1 - Critical (burns, fire, cardiac arrest)",
            "2 - Emergency (heavy bleeding, stroke)",
            "3 - Urgent (broken bone, high fever)",
            "4 - Less urgent (small cut, sprain)",
            "5 - Minor (cold, check-up)" };
        for (int i = 0; i < 5; i++) SendMessageA(hSev, CB_ADDSTRING, 0, (LPARAM)levels[i]);
        SendMessageA(hSev, CB_SETCURSEL, 0, 0);
        hAddBtn = make("BUTTON", "Add patient", BS_PUSHBUTTON, 702, 108, 120, 32, hwnd, ID_ADD);

        make("STATIC", "Number:", 0, 824, 114, 64, 24, hwnd, 0);
        hSearchId = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 888, 110, 50, 28, hwnd, ID_SEARCHID);
        make("STATIC", "Person ID:", 0, 948, 114, 78, 24, hwnd, 0);
        hPersonId = make("EDIT", "", WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL, 1028, 110, 52, 28, hwnd, ID_PERSONID);
        make("BUTTON", "ID card", BS_PUSHBUTTON, 1086, 108, 94, 32, hwnd, ID_IDCARD);
        make("BUTTON", "Medical history", BS_PUSHBUTTON, 1186, 108, 114, 32, hwnd, ID_HISTORY);

        make("BUTTON", "Treat next patient", BS_PUSHBUTTON, 20, 148, 170, 32, hwnd, ID_TREAT);
        make("BUTTON", "Undo treat", BS_PUSHBUTTON, 200, 148, 110, 32, hwnd, ID_UNDO);
        make("BUTTON", "Search by ID", BS_PUSHBUTTON, 320, 148, 120, 32, hwnd, ID_SEARCH);
        make("BUTTON", "Edit by ID", BS_PUSHBUTTON, 450, 148, 110, 32, hwnd, ID_EDIT);
        make("BUTTON", "Remove by ID", BS_PUSHBUTTON, 570, 148, 130, 32, hwnd, ID_REMOVE);
        hMuteBtn = make("BUTTON", "Sound: ON", BS_PUSHBUTTON, 712, 148, 120, 32, hwnd, ID_MUTE);
        hSimBtn = make("BUTTON", "Simulation: OFF", BS_PUSHBUTTON, 842, 148, 150, 32, hwnd, ID_SIM);
        hMorgueBtn = make("BUTTON", "Morgue (0)", BS_PUSHBUTTON, 860, 438, 108, 28, hwnd, ID_MORGUE);
        make("BUTTON", "Daily report", BS_PUSHBUTTON, 450, 438, 125, 28, hwnd, ID_REPORT);
        make("BUTTON", "Public display", BS_PUSHBUTTON, 583, 438, 125, 28, hwnd, ID_DISPLAY);
        make("BUTTON", "Log out", BS_PUSHBUTTON, 716, 438, 125, 28, hwnd, ID_LOGOUT);
        make("BUTTON", "Clear all", BS_PUSHBUTTON, 1002, 148, 110, 32, hwnd, ID_CLEAR);
        make("BUTTON", "Map + Vitals", BS_PUSHBUTTON, 1122, 148, 170, 32, hwnd, ID_MAP);
        make("STATIC", "Number = one visit.   ID = the person, for life.", 0, 966, 76, 340, 22, hwnd, 0);

        hStatus = make("STATIC", "Ready.", SS_CENTERIMAGE | WS_BORDER, 20, 190, 1280, 30, hwnd, ID_STATUS);
        SendMessageA(hStatus, WM_SETFONT, (WPARAM)fontBold, TRUE);

        make("STATIC", "Urgent (Priority Queue)  -  severity 1 to 3, most dangerous on top", SS_LEFT, 20, 230, 460, 22, hwnd, 0);
        make("STATIC", "Normal (FIFO Queue)  -  severity 4 and 5, first come first served", SS_LEFT, 502, 230, 462, 22, hwnd, 0);
        DWORD lbStyle = WS_BORDER | WS_VSCROLL | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY;
        hUrgent = make("LISTBOX", "", lbStyle, 20, 254, 462, 180, hwnd, ID_URGENT);
        hNormal = make("LISTBOX", "", lbStyle, 502, 254, 462, 180, hwnd, ID_NORMAL);
        make("STATIC", "All records (Linked List)", SS_LEFT, 20, 444, 420, 22, hwnd, 0);
        hAll = make("LISTBOX", "", lbStyle, 20, 466, 944, 150, hwnd, ID_ALL);
        SendMessageA(hUrgent, LB_SETITEMHEIGHT, 0, 26);
        SendMessageA(hNormal, LB_SETITEMHEIGHT, 0, 26);
        SendMessageA(hAll, LB_SETITEMHEIGHT, 0, 26);

        loadAll();                                      // bring back yesterday's data
        morgueLoad();                                   // V8: and the morgue
        updateMorgueButton();
        rebuildQueues();
        refreshLists();
        SetTimer(hwnd, 1, 1000, NULL);                  // 1-second tick: clock + escalation
        SetTimer(hwnd, 2, 40, NULL);                    // 40 ms tick: animations
        statusInfo("Ready.  Double-click a patient (or click a figure in the queue line) to open his live vitals.");
        return 0;
    }
    case WM_TIMER:
        if (wp == 1) { onTimer(hwnd); return 0; }
        animTick++;                                     // animation frame
        if (simOn) {                                    // simulation: add and treat patients automatically
            if (++simAddCounter >= SIM_ADD_TICKS) { simAddCounter = 0;   addRandomPatient(); }
            if (++simTreatCounter >= SIM_TREAT_TICKS) { simTreatCounter = 0; treatNext(true); }
        }
        {
            RECT hr = { 0, 0, 1320, 64 };
            InvalidateRect(hwnd, &hr, FALSE);           // animated header
            stepStrip();                                // every person on the hospital floor moves one step
            RECT sr2 = { 0, STRIP_Y, STRIP_W, STRIP_Y + STRIP_H };
            InvalidateRect(hwnd, &sr2, FALSE);          // repaint the floor
            stepWaiters();                              // V8: the queue line slides one step
            RECT wr = { 0, WAIT_Y, 1320, WAIT_Y + WAIT_H };
            InvalidateRect(hwnd, &wr, FALSE);           // repaint the queue line
            if (stepBars()) {                           // bar charts glide smoothly
                RECT dr2 = { DASH_X, DASH_Y, DASH_X + DASH_W, DASH_Y + DASH_H };
                InvalidateRect(hwnd, &dr2, FALSE);
            }
            if (statusFlash > 0) { statusFlash--; InvalidateRect(hStatus, NULL, FALSE); }
            if (ambulanceX > -500) {
                ambulanceX += 14;                       // drive to the right
                if (ambulanceX > 1100) ambulanceX = -1000;
            }
            bool wasFlashing = (newFlashTicks > 0);
            if (newFlashTicks > 0) newFlashTicks--;
            if (criticalWaiting > 0 || wasFlashing) {   // wasFlashing: one last repaint when the flash ends
                InvalidateRect(hUrgent, NULL, FALSE);
                InvalidateRect(hNormal, NULL, FALSE);
                InvalidateRect(hAll, NULL, FALSE);
            }
        }
        return 0;
    case WM_MEASUREITEM: {
        MEASUREITEMSTRUCT* m = (MEASUREITEMSTRUCT*)lp;
        m->itemHeight = 26;
        return TRUE;
    }
    case WM_DRAWITEM:
        drawListItem((DRAWITEMSTRUCT*)lp);
        return TRUE;
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        if ((HWND)lp == hStatus) {
            COLORREF c = statusColor;
            if (statusFlash > 0) c = blend(statusColor, RGB(255, 255, 120), (statusFlash % 4 < 2) ? 80 : 0);
            static HBRUSH flashBrush = NULL;
            if (flashBrush) DeleteObject(flashBrush);
            flashBrush = CreateSolidBrush(c);
            SetBkColor(dc, c);
            SetTextColor(dc, statusTextColor);
            return (LRESULT)flashBrush;
        }
        SetBkColor(dc, bgColor);
        SetTextColor(dc, RGB(0, 90, 82));
        return (LRESULT)bgBrush;
    }
    case WM_ERASEBKGND: {
        RECT r;
        GetClientRect(hwnd, &r);
        FillRect((HDC)wp, &r, bgBrush);
        return 1;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT r;
        GetClientRect(hwnd, &r);
        RECT hdrR = { 0, 0, 1320, 64 };
        if (RectVisible(dc, &hdrR)) drawHeader(dc, r);
        RECT legR = { 0, 70, 1320, 104 };
        if (RectVisible(dc, &legR)) drawLegend(dc);
        RECT sr = { 0, 618, 980, 692 };
        if (RectVisible(dc, &sr)) {
            FillRect(dc, &sr, bgBrush);                 // clear the old statistics text first
            drawStats(dc);
        }
        RECT dashR = { DASH_X, DASH_Y, DASH_X + DASH_W, DASH_Y + DASH_H };
        if (RectVisible(dc, &dashR)) drawDashboard(dc);
        RECT stripR = { 0, STRIP_Y, STRIP_W, STRIP_Y + STRIP_H };
        if (RectVisible(dc, &stripR)) drawStrip(dc);
        RECT waitR = { 0, WAIT_Y, 1320, WAIT_Y + WAIT_H };
        if (RectVisible(dc, &waitR)) drawWaitingRoom(dc);   // V8: the queue line
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {                              // V8: click a figure in the queue line
        int mx = (int)(short)LOWORD(lp);
        int my = (int)(short)HIWORD(lp);
        if (my >= WAIT_Y) {
            int num = waiterAtPoint(mx, my);
            if (num > 0) { openVitalsWindow(hwnd, num); return 0; }
        }
        break;
    }
    case WM_COMMAND:
        if (HIWORD(wp) == LBN_DBLCLK) {                 // V8: double-click a row -> live vitals
            int cid = LOWORD(wp);
            if (cid == ID_URGENT || cid == ID_NORMAL || cid == ID_ALL) {
                HWND src = (HWND)lp;
                int sel = (int)SendMessageA(src, LB_GETCURSEL, 0, 0);
                if (sel >= 0) {
                    int data = (int)SendMessageA(src, LB_GETITEMDATA, sel, 0);
                    int num = (data >> 8) & 0xFFFFFF;
                    if (num > 0) { openVitalsWindow(hwnd, num); return 0; }
                }
            }
            return 0;
        }
        switch (LOWORD(wp)) {
        case ID_ADD:    onAdd(hwnd);    break;
        case ID_TREAT:  onTreat();      break;
        case ID_UNDO:   onUndo();       break;
        case ID_SEARCH: onSearch();     break;
        case ID_EDIT:   onEdit(hwnd);   break;
        case ID_REMOVE: onRemove(hwnd); break;
        case ID_SIM:    onSimToggle();  break;
        case ID_CLEAR:
            if (!isAdmin()) {                       // V10: only the administrator wipes the day
                playSound(5);
                statusError("Only the administrator can clear all records. Log out and sign in as admin.");
                break;
            }
            onClearAll(hwnd);
            logEvent("CLEAR   the whole day was cleared by the administrator");
            break;
        case ID_MORGUE: openMorgueWindow(hwnd); break;              // V8
        case ID_MAP:    openMapWindow(hwnd); break;
        case ID_REPORT:  onDailyReport(); break;                    // V10
        case ID_DISPLAY: openDisplayWindow(hwnd); break;            // V10
        case ID_LOGOUT:  doLogout(hwnd); break;                     // V10
        case ID_IDCARD:  onIdCard(hwnd);  break;            // V7
        case ID_HISTORY: onHistory(hwnd); break;            // V7
        case ID_MUTE:
            soundOn = !soundOn;
            SetWindowTextA(hMuteBtn, soundOn ? "Sound: ON" : "Sound: OFF");
            if (soundOn) playSound(7);
            break;
        }
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        KillTimer(hwnd, 2);
        saveAll();
        logEvent("EXIT    closing the program, the daily report is written one last time");
        writeDailyReport(false);            // V10: the day is never lost when the window closes
        DeleteObject(fontUI); DeleteObject(fontBold); DeleteObject(fontTitle); DeleteObject(fontBig);
        DeleteObject(bgBrush); DeleteObject(statusBrush);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

// ===== PART 20: main =====
int main() {
    srand((unsigned)time(NULL));                      // different random patients every run
    HINSTANCE hInst = GetModuleHandleA(NULL);
    {   // sharp window on high-DPI laptop screens (so the taller window still fits)
        typedef BOOL(WINAPI* DpiFn)(void);
        HMODULE u32 = GetModuleHandleA("user32.dll");
        DpiFn dpiFn = u32 ? (DpiFn)(void*)GetProcAddress(u32, "SetProcessDPIAware") : NULL;
        if (dpiFn) dpiFn();
    }
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "HospitalQueueWnd";
    RegisterClassA(&wc);

    WNDCLASSA wc2 = {};                                // second window class: the map + vitals window
    wc2.lpfnWndProc = MapWndProc;
    wc2.hInstance = hInst;
    wc2.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc2.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc2.lpszClassName = "HospitalMapWnd";
    RegisterClassA(&wc2);

    WNDCLASSA wc3 = {};                                // third window class: the patient record (V7)
    wc3.lpfnWndProc = RecordWndProc;
    wc3.hInstance = hInst;
    wc3.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc3.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc3.lpszClassName = "HospitalRecordWnd";
    RegisterClassA(&wc3);

    WNDCLASSA wc4 = {};                                // fourth window class: the vitals monitor (V8)
    wc4.lpfnWndProc = VitalsWndProc;
    wc4.hInstance = hInst;
    wc4.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc4.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc4.lpszClassName = "HospitalVitalsWnd";
    RegisterClassA(&wc4);

    WNDCLASSA wc5 = {};                                // fifth window class: the morgue (V8)
    wc5.lpfnWndProc = MorgueWndProc;
    wc5.hInstance = hInst;
    wc5.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc5.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc5.lpszClassName = "HospitalMorgueWnd";
    RegisterClassA(&wc5);

    WNDCLASSA wc6 = {};                                // V10: the sign-in screen
    wc6.lpfnWndProc = LoginWndProc;
    wc6.hInstance = hInst;
    wc6.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc6.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc6.lpszClassName = "HospitalLoginWnd";
    RegisterClassA(&wc6);

    WNDCLASSA wc7 = {};                                // V10: the welcome screen
    wc7.lpfnWndProc = SplashWndProc;
    wc7.hInstance = hInst;
    wc7.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc7.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc7.lpszClassName = "HospitalSplashWnd";
    RegisterClassA(&wc7);

    WNDCLASSA wc8 = {};                                // V10: the public display
    wc8.lpfnWndProc = DisplayWndProc;
    wc8.hInstance = hInst;
    wc8.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc8.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc8.lpszClassName = "HospitalDisplayWnd";
    RegisterClassA(&wc8);


    RECT r = { 0, 0, 1320, 970 };                      // client size (floor 694-844, queue line 846-968)
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    HWND hwnd = CreateWindowA("HospitalQueueWnd", "Hospital Emergency Queue", style,
        0, 0, r.right - r.left, r.bottom - r.top,
        NULL, NULL, hInst, NULL);
    if (!hwnd) return 1;
    hMainWnd = hwnd;                                   // V10: kept hidden until somebody signs in
    openSplash();                                      // V10: welcome screen -> sign-in -> the department

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0)) {
        // V10: exhibition shortcuts, whichever control has the focus
        if (m.message == WM_KEYDOWN && hMainWnd && IsWindowVisible(hMainWnd)) {
            if (m.wParam == VK_F5) { PostMessageA(hMainWnd, WM_COMMAND, MAKEWPARAM(ID_TREAT, BN_CLICKED), 0); continue; }
            if (m.wParam == VK_F2) { PostMessageA(hMainWnd, WM_COMMAND, MAKEWPARAM(ID_DISPLAY, BN_CLICKED), 0); continue; }
            if (m.wParam == VK_F9) { PostMessageA(hMainWnd, WM_COMMAND, MAKEWPARAM(ID_REPORT, BN_CLICKED), 0); continue; }
        }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    return 0;
}
