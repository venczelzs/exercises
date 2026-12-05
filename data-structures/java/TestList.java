// TestList.java

import java.util.*;

// =====================================================================================================================
/*
 * @brief Elem
 */
interface Elem {
  String toString();
}

// =====================================================================================================================
/*
 * @brief Int
 */
class Int implements Elem {
  int value;

  public Int(int i) {
    value = i;
  }
  public String toString() {
    return Integer.toString(value);
  }
}

  
// =====================================================================================================================
/*
 * @brief Pos
 */
class Pos {
  Elem value;
  Pos pred, succ;
}

// =====================================================================================================================
/*
 * @brief Elem
 */
class List extends Pos {

  // ===================================================================================================================
  public Pos front() {
    return this;
  }

  // ===================================================================================================================
  public Pos next(Pos p) {
    return p.succ;
  }

  // ===================================================================================================================
  public boolean eol(Pos p) {
    return p.succ == null;
  }

  // ===================================================================================================================
  public boolean isEmpty() {
    return pred == null;
  }

  // ===================================================================================================================
  public List insert(Pos p, Elem e) {
    Pos q = new Pos();
    q.value = e;
    if (!(eol(p) || isEmpty())) {
      q.pred = p;
      q.succ = p.succ;
      p.succ.pred = q;
      p.succ = q;
    } else {
      q.pred = p;
      q.succ = null;
      p.succ = q;
      pred = q;
    }
    return this;
  }

  // ===================================================================================================================
  public Pos pushFront(Elem e) {
    return insert(front(), e);
  }

  // ===================================================================================================================
  public List delete(Pos p) {
    if (isEmpty() || p == front()) return this;

    if (eol(p)) {
      p.pred.succ = null;
      pred = p;
    } else {
      p.pred.succ = p.succ;
      p.succ.pred = p.pred;
    }
    return this;
  }
}

// =====================================================================================================================
/**
 * @brief TestList
 */
public class TestList {

  // ===================================================================================================================
  static void printList(List l) {
    Pos it = l.front();
    String s = "[";
    while (!l.eol(it)) {
      it = l.next(it);
      if (it.value != null)
        s += it.value.toString();
      else
        s = "null";
      if (!l.eol(it))
        s += ", ";
    }
    s += "]";
    System.out.println(s);
  }

  static void testCase_1() {
    List l = new List();
    l.pushFront(new Int(5));
    l.pushFront(new Int(6));
    l.pushFront(new Int(7));
    printList(l);
  }

  // ===================================================================================================================
  public static void main(String[] args) {
    testCase_1();
  }
}

