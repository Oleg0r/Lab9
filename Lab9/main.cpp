#include <iostream>

using namespace std;


    class GeometricFigure {
    protected:
        string name;
        double x1, y1, x2, y2;

    public:     
        GeometricFigure() : name("Фігура"),
            x1(0), y1(0), x2(0), y2(0) {
            cout << "Конструктор базового класу" << endl;
        }

         GeometricFigure(string n, double x1, double y1,
            double x2, double y2)
            : name(n), x1(x1), y1(y1), x2(x2), y2(y2) {
            cout << "Конструктор з параметрами" << endl;
        }

        virtual ~GeometricFigure() {
            cout << "Деструктор базового класу" << endl;
        }

        virtual void display() {
            cout << "\n=== " << name << " ===" << endl;
            cout << "Точка 1: (" << x1 << ", " << y1 << ")" << endl;
            cout << "Точка 2: (" << x2 << ", " << y2 << ")" << endl;
        }

        virtual double calculate() {
            return 0;
        }
    };


    class Line : public GeometricFigure {
    private:
        double length;
        double angle;
        double slope;
        double intercept;

    public:
        Line(double x1, double y1, double x2, double y2)
            : GeometricFigure("Пряма", x1, y1, x2, y2) {
            cout << "Конструктор класу Line" << endl;
            calculateAttributes();
        }

        void calculateAttributes() {
            length = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));

            if (x2 != x1) {
                slope = (y2 - y1) / (x2 - x1);
                angle = atan(slope) * 180.0 / 3.14;
                intercept = y1 - slope * x1;
            }
            else {
                slope = INFINITY;
                angle = 90.0;
                intercept = x1;
            }
        }

        void display() override {
            GeometricFigure::display();
            cout << "Довжина відрізка: " << length << endl;

            if (x2 != x1) {
                cout << "Рівняння прямої: y = " << slope << "x";
                if (intercept >= 0)
                    cout << " + " << intercept << endl;
                else
                    cout << " - " << abs(intercept) << endl;
            }
        }

        double calculate() override {
            return length;
        }
    };

    int main() {
        setlocale(LC_ALL, "uk_UA");
        Line line1(0, 0, 4, 3);
        Line line2(1, 2, 5, 2);

        line1.display();
        line2.display();

        cout << "Довжина прямої 1: " << line1.calculate() << endl;

        return 0;
    }