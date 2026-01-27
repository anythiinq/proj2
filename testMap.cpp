#include "Map.h"

#include <cassert>
#include <iostream>
using namespace std;

// your Map.cpp defines these non-member functions (not declared in Map.h),
// so we forward-declare them here for testing.
bool merg(const Map& m1, const Map& m2, Map& result);
void reassign(const Map& m, Map& result);

int main()
{
    {
        // basic constructor / empty / size
        Map m;
        assert(m.empty());
        assert(m.size() == 0);

        // insert out of order; map should keep keys sorted
        assert(m.insert("Beatrice", 2));
        assert(m.insert("Allison", 4));
        assert(m.insert("Candice", 3));
        assert(!m.empty());
        assert(m.size() == 3);

        // no duplicate insert
        assert(m.insert("Allison", 1) == false);

        // contains + erase (existing + non-existing)
        assert(m.contains("Candice") == true);
        assert(m.erase("Candice") == true);
        assert(m.contains("Candice") == false);
        assert(m.erase("Candice") == false);
        assert(m.size() == 2);

        // insertOrUpdate: update existing + insert new
        assert(m.insertOrUpdate("Allison", 1) == true);
        assert(m.insertOrUpdate("Daisy", 9) == true);
        assert(m.size() == 3);

        // update existing + update missing
        assert(m.update("Beatrice", 7) == true);
        assert(m.update("NotHere", 7) == false);

        // get(key): success + failure should not change output param
        ValueType v = -123;
        assert(m.get("Beatrice", v) == true);
        assert(v == 7);

        v = -456;
        assert(m.get("NotHere", v) == false);
        assert(v == -456);

        // get(i): in range returns i-th key in sorted order
        KeyType k;
        ValueType v2;

        assert(m.get(0, k, v2) == true);
        assert(k == "Allison" && v2 == 1);

        assert(m.get(1, k, v2) == true);
        assert(k == "Beatrice" && v2 == 7);

        assert(m.get(2, k, v2) == true);
        assert(k == "Daisy" && v2 == 9);

        // get(i): out of range should leave params unchanged
        k = "KEEP";
        v2 = 999;
        assert(m.get(-1, k, v2) == false);
        assert(k == "KEEP" && v2 == 999);

        assert(m.get(3, k, v2) == false);
        assert(k == "KEEP" && v2 == 999);
    }

    {
        // swap tests
        Map a;
        a.insert("b", 2);
        a.insert("a", 1);

        Map b;
        b.insert("x", 24);

        a.swap(b);

        assert(a.size() == 1);
        assert(a.contains("x"));
        ValueType vx = 0;
        assert(a.get("x", vx) && vx == 24);

        assert(b.size() == 2);
        assert(b.contains("a") && b.contains("b"));

        // after swap, both maps should still behave normally
        assert(a.insert("y", 25));
        assert(a.contains("y"));
        assert(b.erase("a"));
        assert(!b.contains("a"));
    }

    {
        // copy constructor: deep copy + independence
        Map m;
        m.insert("a", 1);
        m.insert("b", 2);
        m.insert("c", 3);

        Map copy(m);
        assert(copy.size() == 3);
        assert(copy.contains("a") && copy.contains("b") && copy.contains("c"));

        // changing original shouldn't change copy
        assert(m.update("b", 200));
        assert(m.erase("c"));

        ValueType vb = 0;
        assert(copy.get("b", vb) && vb == 2);
        assert(copy.contains("c") == true);

        // changing copy shouldn't change original
        assert(copy.update("a", 1000));
        ValueType va = 0;
        assert(m.get("a", va) && va == 1);
    }

    {
        // reassign tests (based on spec: each key gets the value of the next key,
        // and the last key gets the value of the first key)
        Map m;
        m.insert("ann", 10);
        m.insert("bob", 20);
        m.insert("cat", 30);

        Map r;
        reassign(m, r);

        assert(r.size() == 3);
        ValueType v = 0;

        assert(r.get("ann", v) && v == 30); // ann gets cat's value (wrap-around)
        assert(r.get("bob", v) && v == 10); // bob gets ann's value
        assert(r.get("cat", v) && v == 20); // cat gets bob's value

        // reassign empty
        Map empty;
        Map r2;
        r2.insert("junk", 123);
        reassign(empty, r2);
        assert(r2.size() == 0);
        assert(r2.empty());
    }

    {
        // merg tests (based on typical spec: union into result;
        // if same key in both with different values, omit that key and return false)
        Map m1;
        m1.insert("a", 1);
        m1.insert("b", 2);

        Map m2;
        m2.insert("c", 3);
        m2.insert("d", 4);

        Map out;
        assert(merg(m1, m2, out) == true);
        assert(out.size() == 4);
        assert(out.contains("a") && out.contains("b") && out.contains("c") && out.contains("d"));

        // conflict case
        Map x1;
        x1.insert("k", 1);
        x1.insert("same", 10);

        Map x2;
        x2.insert("same", 99);  // conflict
        x2.insert("z", 26);

        Map out2;
        bool ok = merg(x1, x2, out2);
        assert(ok == false);

        // still should have the non-conflicting keys; conflicting key should be absent
        assert(out2.contains("k") == true);
        assert(out2.contains("z") == true);
        assert(out2.contains("same") == false);
    }

    cout << "all tests passed\n";
}
