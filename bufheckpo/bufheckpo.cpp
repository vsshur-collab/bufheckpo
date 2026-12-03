#include <iostream>
#include <string>
#include <Windows.h>
#include <stdexcept>
#include <fstream>

using namespace std;

class Geroy
{
private: // всё, что идёт ниже до следующего модификатора доступа, скрыто снаружи и доступно только внутри самого класса Geroy.
    string imya;
    int hp;
    int uron;

public: // всё ниже открыто для использования снаружи класса.
    virtual ~Geroy() {} // деструктор - метод класса, вызывается при удалеии обьекта через указатель осовобождается память
    Geroy(string imyaGeroya, int zdorovie, int sila) // конструктор: вызывается при создании героя и принимает имя, здоровье и силу.
    {
        imya = imyaGeroya;
        hp = zdorovie;
        uron = sila;
    }

    string getImya() const // объявляет метод чтения имени (const значит, что метод не меняет сам объект).
    {
        return imya;
    }

    int getHp() const
    {
        return hp;
    }

    void setHp(int newHp) {
        hp = newHp;
    }

    int getUron() const
    {
        return uron;
    }

    virtual int ataka() const // виртуальный метод атаки: наследники могут переопределить его по-своему.
    {
        return uron;
    }
    void poluchitUron(int silaAtaki) // метод нанесения урона герою (void значит, что он ничего не возвращает).
    {
        if (silaAtaki < 0)
            throw invalid_argument("Урон не может быть отрицательным"); // если урон меньше нуля, выбрасывает ошибку invalid_argument с этим текстом.

        hp -= silaAtaki;

        if (hp < 0)
            hp = 0;
    }
};

class Voin : public Geroy // создаёт класс Voin, который наследует всё открытое из Geroy
{
public:
    Voin() : Geroy("Воин", 120, 20)
    {
    }

    int ataka() const override // переопределяет метод ataka() из базового класса Geroy
    {
        return getUron();
    }
};

class Luchnik : public Geroy
{
public:
    Luchnik() : Geroy("Лучник", 90, 25)
    {
    }

    int ataka() const override
    {
        return getUron() + 5;
    }
};

class Mag : public Geroy
{
public:
    Mag() : Geroy("Маг", 80, 30)
    {
    }
    int ataka() const override
    {
        return getUron() + 4;
    }
};

void sohranitIgru(Geroy* geroi[], int g, int p) {
    ofstream file("save.txt");

    if (!file) {
        cout << "Ошибка, игра не сохранилась" << endl;
        return;
    }
 
    file << g << endl;
    file << p << endl;
    file << geroi[g - 1]->getHp() << endl;
    file << geroi[p - 1]->getHp() << endl;

    file.close();

    if (file.fail()) {
        cout << "Ошибка, игра не записалась" << endl;
        return;
    }
    cout << "Игра сохранена" << endl;
}

bool zagruzitIgru(Geroy* geroi[], int& g, int& p) {
    ifstream file("save.txt");
    int newG, newP, hp1, hp2;
    int maxHp[] = { 120, 90, 80 };
    if (!(file >> newG >> newP >> hp1 >> hp2)) {
        cout << "Нету сохранения" << endl;
        return false;
    }
    if (newG < 1 || newG > 3 ||
        newP < 1 || newP > 3 ||
        newG == newP ||
        hp1 <= 0 || hp2 <= 0 ||
        hp1 > maxHp[newG - 1] ||
        hp2 > maxHp[newP - 1]) {
        cout << "Некорректное сохранение" << endl;
        return false;
    }
    g = newG;
    p = newP;
    geroi[g - 1]->setHp(hp1);
    geroi[p - 1]->setHp(hp2);
    file.close();
    cout << "Игра загружена" << endl;
    return true;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try
    {
        Voin voin;
        Luchnik luchnik;
        Mag mag;

        Geroy* geroi[] = { &voin, &luchnik, &mag };

        int viborGeroya;
        int viborProtivnika;
        int menu;

        cout << "1. Новая игра\n";
        cout << "2. Загрузить игру\n";
        cout << "0. Выход\n";
        cin >> menu;

        if (menu == 0)
            return 0;

        if (menu == 2)
        {
            if (!zagruzitIgru(geroi, viborGeroya, viborProtivnika))
                return 0;
        }
        else if (menu == 1)
        {
            cout << "\nВыберите героя:\n";
            cout << "1. Воин\n";
            cout << "2. Лучник\n";
            cout << "3. Маг\n";

            do
            {
                cin >> viborGeroya;
            } while (viborGeroya < 1 || viborGeroya > 3);

            cout << "\nВыберите противника:\n";

            for (int i = 0; i < 3; i++)
            {
                if (i + 1 != viborGeroya)
                    cout << i + 1 << ". "
                    << geroi[i]->getImya() << endl;
            }

            do
            {
                cin >> viborProtivnika;
            } while (viborProtivnika < 1 ||
                viborProtivnika > 3 ||
                viborProtivnika == viborGeroya);
        }
        else
        {
            return 0;
        }

        Geroy* igrok = geroi[viborGeroya - 1];
        Geroy* protivnik = geroi[viborProtivnika - 1];


        cout << "\n Забив \n";
        cout << igrok->getImya() << " VS "
            << protivnik->getImya() << "\n";

        int deystvie;

        while (igrok->getHp() > 0 && protivnik->getHp() > 0)
        {
            cout << "\n---------------\n";
            cout << igrok->getImya() << " | HP: "
                << igrok->getHp() << "\n";
            cout << protivnik->getImya() << " | HP: "
                << protivnik->getHp() << "\n";

            cout << "\nВаш ход:\n";
            cout << "1. Атаковать\n";
            cout << "2. Защищаться\n";
            cout << "3. Сохранить игру\n";
            cout << "4. Загрузить игру\n";

            while (true)
            {
                cout << "Выберите действие (1-4): ";
                cin >> deystvie;

                if (cin && (deystvie == 1 || deystvie <= 4)) // проверяет, что ввод корректен и выбрано 1 или 2. 
                    break;

                cout << "Введите от 1 до 4.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            if (deystvie == 3)
            {
                sohranitIgru(geroi, viborGeroya, viborProtivnika);
                continue;
            }

            if (deystvie == 4)
            {
                if (zagruzitIgru(geroi, viborGeroya, viborProtivnika))
                {
                    igrok = geroi[viborGeroya - 1];
                    protivnik = geroi[viborProtivnika - 1];
                }
                continue;
            }

            if (deystvie == 1)
            {
                protivnik->poluchitUron(igrok->ataka()); // вызывает метод атаки игрока (igrok->ataka()) и передаёт этот урон противнику через poluchitUron(...)

                cout << "\nВы нанесли "
                    << igrok->ataka() << " урона\n";
            }
            else
            {
                cout << "\nВы защищаетесь\n";
            }

            if (protivnik->getHp() <= 0)
            {
                cout << "\nGG EZ\n";
                break;
            }

            int uronProtivnika = protivnik->ataka();

            if (deystvie == 2)
            {
                uronProtivnika /= 2; // елит uronProtivnika на 2 (целочисленное деление) и записывает результат обратно 
            }

            igrok->poluchitUron(uronProtivnika);

            cout << "Противник нанёс "
                << uronProtivnika << " урона\n";

            if (igrok->getHp() <= 0)
            {
                cout << "\n лох проиграл (Тимофей Александрович не лох).\n";
                cout << "Игра окончена.\n";
                break;
            }
        }
    }
    catch (const exception& oshibka) // перехватывает любое стандартное исключение (exception), пойманное внутри try.
    {
        cout << "Ошибка: " << oshibka.what() << "\n";
        return 1;
    }

    return 0;
}