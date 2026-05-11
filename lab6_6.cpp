
#include <iostream>

using namespace std;

template <class T>
class FlexibleArray
{
private:

    T* arr;          // Ã‡ÒË‚
    int size;        // –ÓÁÏ≥ Ï‡ÒË‚Û

public:

    // =================  ŒÕ—“–” “Œ– =================

    FlexibleArray(int s = 0)
    {
        size = s;

        if (size > 0)
        {
            arr = new T[size];
        }
        else
        {
            arr = nullptr;
        }
    }



    // ================= ƒ≈—“–” “Œ– =================

    ~FlexibleArray()
    {
        delete[] arr;
    }



    // ================= ≤“≈–¿“Œ– =================

    T* begin()
    {
        return arr;
    }

    T* end()
    {
        return arr + size;
    }



    // ================= √–”œŒ¬≈ ƒŒƒ¿¬¿ÕÕﬂ =================

    void groupAdd(T* first, T* last)
    {
        int count = last - first;

        T* newArr = new T[size + count];

        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }

        for (int i = 0; i < count; i++)
        {
            newArr[size + i] = first[i];
        }

        delete[] arr;

        arr = newArr;

        size += count;
    }



    // ================= √–”œŒ¬≈ ¬»ƒ¿À≈ÕÕﬂ =================

    void groupRemove(int start, int count)
    {
        if (start < 0 || start >= size)
        {
            return;
        }

        if (start + count > size)
        {
            count = size - start;
        }

        T* newArr = new T[size - count];

        int j = 0;

        for (int i = 0; i < size; i++)
        {
            if (i < start || i >= start + count)
            {
                newArr[j++] = arr[i];
            }
        }

        delete[] arr;

        arr = newArr;

        size -= count;
    }



    // ================= √–”œŒ¬¿ «¿Ã≤Õ¿ =================

    void groupReplace(int start, int count, T value)
    {
        for (int i = start; i < start + count && i < size; i++)
        {
            arr[i] = value;
        }
    }



    // ================= œŒÿ”  ≈À≈Ã≈Õ“¿ =================

    int findElement(T value)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i] == value)
            {
                return i;
            }
        }

        return -1;
    }



    // ================= œŒÿ”  √–”œ» ≈À≈Ã≈Õ“≤¬ =================

    int findGroup(T* first, T* last)
    {
        int count = last - first;

        for (int i = 0; i <= size - count; i++)
        {
            bool found = true;

            for (int j = 0; j < count; j++)
            {
                if (arr[i + j] != first[j])
                {
                    found = false;
                    break;
                }
            }

            if (found)
            {
                return i;
            }
        }

        return -1;
    }



    // ================= «Œ¬Õ≤ÿÕﬂ ‘”Õ ÷≤ﬂ-ÿ¿¡ÀŒÕ ¬»¬Œƒ” =================

    template <class U>
    friend ostream& operator<<(ostream& os, FlexibleArray<U>& obj);



    // ================= "Õ≈ÿ¿¡ÀŒÕÕ¿" ‘”Õ ÷≤ﬂ ¬»¬Œƒ” =================

    friend istream& operator>>(istream& is, FlexibleArray& obj)
    {
        cout << "Input " << obj.size << " elements:" << endl;

        for (int i = 0; i < obj.size; i++)
        {
            cout << "element[" << i << "] = ";
            is >> obj.arr[i];
        }

        return is;
    }
};



// ================= «Œ¬Õ≤ÿÕﬂ ‘”Õ ÷≤ﬂ-ÿ¿¡ÀŒÕ =================

template <class U>
ostream& operator<<(ostream& os, FlexibleArray<U>& obj)
{
    for (int i = 0; i < obj.size; i++)
    {
        os << obj.arr[i] << " ";
    }

    os << endl;

    return os;
}



// ================= MAIN =================

int main()
{
    // ≤ÌÒÚ‡Ìˆ≥˛‚‡ÌÌˇ ¯‡·ÎÓÌ≥‚
    FlexibleArray<int> A(5);
    FlexibleArray<double> B(3);

    cout << "Input array A:" << endl;
    cin >> A;

    cout << endl;
    cout << "Input array B:" << endl;
    cin >> B;

    int choice;

    do
    {
        cout << endl;
        cout << "========== MENU ==========" << endl;
        cout << "1 - Print array A" << endl;
        cout << "2 - Group add" << endl;
        cout << "3 - Group remove" << endl;
        cout << "4 - Group replace" << endl;
        cout << "5 - Find element" << endl;
        cout << "6 - Find group" << endl;
        cout << "7 - Iterator output" << endl;
        cout << "8 - Print array B" << endl;
        cout << "0 - Exit" << endl;
        cout << "Choose: ";

        cin >> choice;

        switch (choice)
        {

            // ================= PRINT ARRAY A =================

        case 1:
        {
            cout << endl;
            cout << "Array A:" << endl;
            cout << A;

            break;
        }



        // ================= GROUP ADD =================

        case 2:
        {
            int n;

            cout << "How many elements add? ";
            cin >> n;

            int* temp = new int[n];

            for (int i = 0; i < n; i++)
            {
                cout << "element[" << i << "] = ";
                cin >> temp[i];
            }

            A.groupAdd(temp, temp + n);

            cout << "Group added!" << endl;

            delete[] temp;

            break;
        }



        // ================= GROUP REMOVE =================

        case 3:
        {
            int start;
            int count;

            cout << "Input start index: ";
            cin >> start;

            cout << "Input count: ";
            cin >> count;

            A.groupRemove(start, count);

            cout << "Group removed!" << endl;

            break;
        }



        // ================= GROUP REPLACE =================

        case 4:
        {
            int start;
            int count;
            int value;

            cout << "Input start index: ";
            cin >> start;

            cout << "Input count: ";
            cin >> count;

            cout << "Input new value: ";
            cin >> value;

            A.groupReplace(start, count, value);

            cout << "Group replaced!" << endl;

            break;
        }



        // ================= FIND ELEMENT =================

        case 5:
        {
            int value;

            cout << "Input element: ";
            cin >> value;

            int pos = A.findElement(value);

            if (pos != -1)
            {
                cout << "Element found at position: " << pos << endl;
            }
            else
            {
                cout << "Element not found!" << endl;
            }

            break;
        }



        // ================= FIND GROUP =================

        case 6:
        {
            int n;

            cout << "How many elements in group? ";
            cin >> n;

            int* temp = new int[n];

            for (int i = 0; i < n; i++)
            {
                cout << "group[" << i << "] = ";
                cin >> temp[i];
            }

            int pos = A.findGroup(temp, temp + n);

            if (pos != -1)
            {
                cout << "Group found at position: " << pos << endl;
            }
            else
            {
                cout << "Group not found!" << endl;
            }

            delete[] temp;

            break;
        }



        // ================= ITERATOR =================

        case 7:
        {
            cout << "Iterator output:" << endl;

            for (int* it = A.begin(); it != A.end(); it++)
            {
                cout << *it << " ";
            }

            cout << endl;

            break;
        }



        // ================= PRINT ARRAY B =================

        case 8:
        {
            cout << endl;
            cout << "Array B:" << endl;
            cout << B;

            break;
        }



        // ================= EXIT =================

        case 0:
        {
            cout << "Program finished!" << endl;
            break;
        }



        default:
        {
            cout << "Wrong choice!" << endl;
        }

        }

    } while (choice != 0);

    system("pause");
    return 0;
}