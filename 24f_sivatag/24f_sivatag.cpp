
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<string> feldarabol(string sor, char elvalasztojel) {
    stringstream ss(sor);  // a sor stringbõl csinalunk egy stream-et, amin végig lehet majd menni.
    string mezo; // ebbe fogjuk tölteni a beolvasott dolgokat, ezek lesznek most a mezök.
    vector<string> mezok; // ide gyujtjuk a mezõket, ezt adjuk majd vissza.

    while (getline(ss, mezo, elvalasztojel)) { // Addig menjen az olvasas, amig lehet. A getline valójában ad vissza értéket: Azt, hogy van-e még értelme folytatni az olvasást. Hamisat ad vissza, ha a végére ért.
        mezok.push_back(mezo); // a beolvasott mezõt betesszük a mezõk közé.
    }
    return mezok;
}

static vector<string> beolvas(const string& fajlnev) {
    ifstream file(fajlnev);
    string sor;

    vector<string> result;

    while (getline(file, sor))   // "827V36S452..."
    {
        result.push_back(sor);
    }

    return result;
}

vector<int> keres(const vector<string>& m, const char& c) {
    const int N = m.size();
    const int M = m[0].size();
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            if (m[i][j]==c)
            {
                return { i,j };
            }
        }
    }
    return { -1,-1 };
}

const int FELFEDEZETLEN = 0; // felfedezetlen és feldolgozatlan
const int FELFEDEZETT = 1;   // felfedezett   de feldolgozatlan
const int FELDOLGOZOTT = 2;    // felfedezett   és feldolgozott

vector<vector<int>> szomszedai(const vector<string>& m, const vector<int>& ennek) {
    vector<vector<int>> szomszedok;
    int i = ennek[0];
    int j = ennek[1];
    const int N = m.size();
    const int M = m[0].size();

    if (0     <= i - 1 && m[i - 1][j] != 'V') szomszedok.push_back({ i - 1, j });
    if (i + 1 <  N     && m[i + 1][j] != 'V') szomszedok.push_back({ i + 1, j });
    if (0     <= j - 1 && m[i][j - 1] != 'V') szomszedok.push_back({ i, j - 1 });
    if (j + 1 <  M     && m[i][j + 1] != 'V') szomszedok.push_back({ i, j + 1 });

    return szomszedok;
}

vector<vector<int>> ugralgatos_kiolvasas(vector<vector<vector<int>>>& honnan, vector<int> start, vector<int> end) {
    vector<int> akt = end;
    vector<vector<int>> lepesek;
    while (akt != start)
    {
        lepesek.push_back(akt);
        akt = honnan[akt[0]][akt[1]];
    }
    lepesek.push_back(start);
    reverse(lepesek.begin(), lepesek.end()); // ez visszafordítja
    return lepesek;
}


vector<vector<int>> legrovidebb_ut(const vector<string>& m, const vector<int>& start) {
    const int N = m.size();
    const int M = m[0].size();
    queue<vector<int>> todos;
    todos.push(start);

    vector<vector<int>> szine(N, vector<int>(M,FELFEDEZETLEN));

    vector<vector<vector<int>>> honnan(N, vector<vector<int>>(M, vector<int>(2,-1)));

    honnan[start[0]][start[1]] = { -2 , -2};

    while (!todos.empty())
    {
        vector<int> a = todos.front();
        todos.pop();
        if (m[a[0]][a[1]] == 'K')
        {
            return ugralgatos_kiolvasas(honnan, start, a);
        }

        szine[a[0]][a[1]] = FELDOLGOZOTT;

        for (vector<int>& sz : szomszedai(m, a))
        {
            if (szine[sz[0]][sz[1]] == FELFEDEZETLEN)
            {
                honnan[sz[0]][sz[1]] = a;
                todos.push(sz);
                szine[sz[0]][sz[1]] = FELFEDEZETT;
            }
        }
    }
    return vector<vector<int>>();
}

enum class Color {
    Default,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White
};

void Ki(const char& text, Color color) {
    auto color_code = [](Color color) {
        switch (color) {
        case Color::Red: return "\033[31m";
        case Color::Green: return "\033[32m";
        case Color::Yellow: return "\033[33m";
        case Color::Blue: return "\033[34m";
        case Color::Magenta: return "\033[35m";
        case Color::Cyan: return "\033[36m";
        case Color::White: return "\033[37m";
        default: return "\033[0m";
        }
        };
    cout << color_code(color) << text << "\033[0m";
}

bool Bennevane(int i, int j, const vector<vector<int>>& szamparlista) {
    for (const vector<int>& szampar : szamparlista)
        if (szampar[0]==i && szampar[1]==j)
            return true;
    return false;
}

void utvonal_rajzolasa(const vector<string>& m, const vector<vector<int>>& utvonal) {
    const int N = m.size();
    const int M = m[0].size();
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            if (m[i][j] == 'V')
            {
                Ki(m[i][j], Color::Blue);
            } 
            else if (m[i][j] == 'K')
            {
                Ki(m[i][j], Color::Yellow);
            }
            else if (Bennevane(i, j, utvonal))
            {
                Ki(m[i][j], Color::Red);
            }
            else
            {
                Ki(m[i][j], Color::White);
            }
            cout << " ";
        }
        cout << endl;
    }
}

int main()
{
    vector<string> m = beolvas("input.txt");

    vector<vector<int>> result = legrovidebb_ut(m, keres(m, 'S'));

    cout << " ez az útvonal: " << endl;

    for (vector<int>& p : result)
    {
        cout << "(" << p[0] << ";" << p[1] << ") -- ";
    }
    cout << endl;

    utvonal_rajzolasa(m, result);



}