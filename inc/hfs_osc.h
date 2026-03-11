#ifndef _HFS_OSC_HPP_
#define _HFS_OSC_HPP_
#include <limits>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <cassert>

using namespace std;

/******************************************************************************
 * Ñ­»·Êý×éµÄÊµÏÖ
 * ¸ú´«Í³Ñ­»·Êý×éµÄÇø±ð£ºµÚ0¸öÔªËØÊÇ×îÐÂÔªËØ£¬µÚ-1¸öÔªËØÎª´ÎÐÂÔªËØ£¬ÒÔ´ËÀàÍÆ
 ******************************************************************************/
inline int ComputeIntTimeDiff(unsigned int t0, unsigned int t1){
	if ((t0 <= 113000) && (t1 >= 130000))
		return ComputeIntTimeDiff(t0, 113000) + ComputeIntTimeDiff(130000, t1);
	unsigned int h0, h1, m0, m1, s0, s1, hm0, hm1;
	h0 = t0 / 10000;
	h1 = t1 / 10000;
	hm0 = t0 / 100;
	hm1 = t1 / 100;
	m0 = hm0 % 100;
	m1 = hm1 % 100;
	s0 = t0 % 100;
	s1 = t1 % 100;
	if ((h0 >= 24) || (h1 >= 24) || (m0 >= 60) || (m1 >= 60) || (s0 >= 60) || (s1 >= 60))
		return -9999999; //锟斤拷式锟斤拷锟皆ｏ拷锟斤拷锟节硷拷锟斤拷锟街�
	return (h1 - h0) * 3600 + (m1 - m0) * 60 + (s1 - s0);
}


template<class T>
class hfs_cbuffer {
public:
  hfs_cbuffer(int n):MAXSIZE(n),head(0) {
    cbuf = new T[n];
    assert(cbuf);
  }
  virtual ~hfs_cbuffer() {
    if(cbuf) {
      delete cbuf;
      cbuf = NULL;
    }
  }
  inline
  hfs_cbuffer *add(T x) {
    cbuf[(head++) % MAXSIZE] = x;
    if (head>=MAXSIZE*2)
      head=head-MAXSIZE;
    return this;
  }
  inline
  T&  get(int k) { // k=0:È¡×îÐÂtÊ±¿Ì£¬k=-1:È¡t-1Ê±¿Ì£¬ÒÔ´ËÀàÍÆ
    //assert(k < MAXSIZE && k < head)  // todo: if -k >= MAXSIZE, error!
    return cbuf[(head-1+k)%MAXSIZE];
  }
  inline
  T& operator[](int k) { // k=0:È¡×îÐÂtÊ±¿Ì£¬k=-1:È¡t-1Ê±¿Ì£¬ÒÔ´ËÀàÍÆ
    //assert(k < MAXSIZE && k < head)  // todo: if -k >= MAXSIZE, error!
    return cbuf[(head-1+k)%MAXSIZE];
  }
  inline
  int size() {
    return head>=MAXSIZE ? MAXSIZE:head;
  }
  inline
  bool full() {
    return head >= MAXSIZE;
  }
  inline
  void clear() {
    head = 0;
  }
  inline
  int capacity() {
    return MAXSIZE;
  }

private:
  hfs_cbuffer() {}

protected:
  T *cbuf;
  int MAXSIZE, head;
};

/*************************************************************************************
 * ÒÔÃæ°åÎª´æÈ¡¶ÔÏóµÄÑ­»·Êý×é
 * ¸ú´«Í³Ñ­»·Êý×éµÄÇø±ð£ºµÚ0¸öÔªËØÊÇ×îÐÂÔªËØ£¬µÚ-1¸öÔªËØÎª´ÎÐÂÔªËØ£¬ÒÔ´ËÀàÍÆ
 *************************************************************************************/
template<class T>
class hfs_cbuf_panel {
public:
  hfs_cbuf_panel(int ntkr, int winLen):NTKR(ntkr),WINLEN(winLen),head(0) {
    assert(ntkr>0 && winLen>0);
    cbuf = new T[ntkr * winLen];
    assert(cbuf);
  }

  int ncol() {
    return NTKR;
  }

  int nrow() {
    return WINLEN;
  }

  inline
  hfs_cbuf_panel* add_panel() {
    //cbuf[(head++) % WINLEN] = x;
    head++;
    if (head>=WINLEN*2)
      head=head-WINLEN;
    return this;
  }

  inline
  T*  get_panel(int k) { // k=0:È¡×îÐÂtÊ±¿Ì£¬k=-1:È¡t-1Ê±¿Ì£¬ÒÔ´ËÀàÍÆ
    //assert(k < WINLEN && k < head)  // todo: if -k >= WINLEN, error!
    return cbuf[((head-1+k)%WINLEN)*NTKR];
  }
  
  inline
  int size() {
    return head>=WINLEN ? WINLEN:head;
  }
  inline
  bool full() {
    return head >= WINLEN;
  }

  inline
  T&  get(int k, int icol) { // k=0:È¡×îÐÂtÊ±¿Ì£¬k=-1:È¡t-1Ê±¿Ì£¬ÒÔ´ËÀàÍÆ
    //assert(k < MAXSIZE && k < head)  // todo: if -k >= MAXSIZE, error!
    return cbuf[((head-1+k)%WINLEN)*NTKR + icol];
  }

  inline
  T& operator()(int k, int icol) { // k=0:È¡×îÐÂtÊ±¿Ì£¬k=-1:È¡t-1Ê±¿Ì£¬ÒÔ´ËÀàÍÆ
    //assert(k < MAXSIZE && k < head)  // todo: if -k >= MAXSIZE, error!
    return cbuf[((head-1+k)%WINLEN)*NTKR + icol];
  }

protected:
  T  *cbuf;
  int NTKR,WINLEN;
  int head;
};


/*************************************************************************************
 * Ö¸±ê¼ÆËãÒýÇæ£¬½çÃæÀà£¬Ä£°åÀà
 * ÊäÈë£º±êÁ¿»òÕßtuple»òÕßstruct
 * Êä³ö£º±êÁ¿»òÕßtuple»òÕßstruct
 *************************************************************************************/
template<class X, class T>
class hfs_base_osc{
public:
  virtual hfs_base_osc* on_new_value(X x) = 0;
  virtual hfs_base_osc* update_value(X x){
	  return NULL;
  }
  virtual T get_osc() = 0;
};


class CMAX : public hfs_base_osc<double,double> {
private:
  double *cbuf;
  int MAXSIZE;
  int head;
public:
  CMAX(int n) {
    cbuf = new double[n+1];
    MAXSIZE=n;
    head=0;
  }
  virtual ~CMAX(){
    delete []cbuf;
  }
  double get_osc() {
    double value=std::numeric_limits<double>::min();
    for (int i=0;i<min(MAXSIZE,head);++i){
      value=value>cbuf[i]?value:cbuf[i];
    }
    return value;
  }

  hfs_base_osc * on_new_value(double k){
    cbuf[(head++) % MAXSIZE] = k;
    if (head>=MAXSIZE*2)
      head=head-MAXSIZE;
    return this;
  }
  hfs_base_osc * update_value(double k){
    cbuf[(head+MAXSIZE-1) % MAXSIZE] = k;
    return this;
  }

};


class CMIN : public hfs_base_osc<double,double> {
private:
  double *cbuf;
  int MAXSIZE;
  int head;
public:
  CMIN(int n) {
    cbuf = new double[n+1];
    MAXSIZE=n;
    head=0;
  }
  virtual ~CMIN(){
    delete []cbuf;
  }
  double get_osc() {
    double value=std::numeric_limits<double>::max();
    for (int i=0;i<min(MAXSIZE,head);++i){
      value=value<cbuf[i]?value:cbuf[i];
    }
    return value;
  }

  hfs_base_osc * on_new_value(double k){
    cbuf[(head++) % MAXSIZE] = k;
    if (head>=MAXSIZE*2)
      head=head-MAXSIZE;
    return this;
  }
  hfs_base_osc * update_value(double k){
    cbuf[(head+MAXSIZE-1) % MAXSIZE] = k;
    return this;
  }

};




struct CArg {
	double val;
	int    offset;
};

class CArgMaxYJW : public hfs_base_osc<unsigned int, CArg> {
	struct node {
		node* prev, * next;
		int nidx;
		unsigned int val;
		int cbidx;
	};

private:
	node* pool, * head, * tail;
	int N;
	int freeK;
	CArg out;

	node** cbuf;
	int begk, endk;

private:
	node* get_free_node() {
		node* nd = pool + freeK;
		freeK++;
		freeK = (freeK) % (N + 1);
		return nd;
	}

public:
	CArgMaxYJW(int n) :N(n) {
		pool = new node[n + 3];
		for (int i = 0; i < n + 3; i++) {
			pool[i].prev = pool[i].next = NULL;
			pool[i].nidx = i;
		}
		head = pool + n + 1;
		tail = pool + n + 2;
		head->next = tail;
		tail->prev = head;

		freeK = 0;

		cbuf = new node * [n];
		begk = 0;
		endk = -1;
	}

	virtual ~CArgMaxYJW() {
		delete pool;
	}

	CArg get_osc() {
		node* nd = head->next;
		out.val = nd->val;
		out.offset = nd->cbidx <= endk ? nd->cbidx - endk : nd->cbidx - (endk + N);
		return out;
	}
	hfs_base_osc * on_new_value(unsigned int val) {
		node* nnd = get_free_node();
		nnd->val = val;
		nnd->prev = tail->prev;
		nnd->next = tail;
		tail->prev->next = nnd;
		tail->prev = nnd;

		for (node* nd = nnd->prev; nd && nd != head && nd->val < nnd->val; nd = nd->prev) {
			nd->prev->next = nnd;
			nnd->prev = nd->prev;
		}
		int ek1 = (endk + 1) % N;
		if (endk >= 0 && ek1 == begk) { //full
			node* first = cbuf[begk];
			node* top = head->next;
			if (top != tail && top == first) {
				head->next = top->next;
				top->next->prev = head;
			}
			cbuf[ek1] = nnd;
			begk = (begk + 1) % N;
		}
		else if (endk < 0) {
			cbuf[begk] = nnd;
		}
		else {
			cbuf[ek1] = nnd;
		}
		nnd->cbidx = ek1;
		endk = ek1;

		return this;
	}

	hfs_base_osc* update_value(unsigned int k) {
		return this;
	}

};

class CArgMinYJW : public hfs_base_osc<unsigned int, CArg> {
	struct node {
		node* prev, * next;
		int nidx;
		double val;
		int cbidx;
	};

private:
	node* pool, * head, * tail;
	int N;
	int freeK;
	CArg out;

	node** cbuf;
	int begk, endk;


private:
	node* get_free_node() {
		node* nd = pool + freeK;
		freeK++;
		freeK = (freeK) % (N + 1);
		return nd;
	}

public:
	CArgMinYJW(int n) :N(n) {
		pool = new node[n + 3];
		for (int i = 0; i < n + 3; i++) {
			pool[i].prev = pool[i].next = NULL;
			pool[i].nidx = i;
		}
		head = pool + n + 1;
		tail = pool + n + 2;
		head->next = tail;
		tail->prev = head;

		freeK = 0;

		cbuf = new node * [n];
		begk = 0;
		endk = -1;
	}
	virtual ~CArgMinYJW() {
		delete pool;
	}

	CArg get_osc() {
		node* nd = head->next;
		out.val = nd->val;
		out.offset = nd->cbidx <= endk ? nd->cbidx - endk : nd->cbidx - (endk + N);
		return out;
	}

	hfs_base_osc * on_new_value(unsigned int val) {
		node* nnd = get_free_node();
		nnd->val = val;
		nnd->prev = tail->prev;
		nnd->next = tail;
		tail->prev->next = nnd;
		tail->prev = nnd;

		for (node* nd = nnd->prev; nd && nd != head && nd->val > nnd->val; nd = nd->prev) {
			nd->prev->next = nnd;
			nnd->prev = nd->prev;
		}

		int ek1 = (endk + 1) % N;
		if (endk >= 0 && ek1 == begk) { //full
			node* first = cbuf[begk];
			node* top = head->next;
			if (top != tail && top == first) {
				head->next = top->next;
				top->next->prev = head;
			}
			nnd->cbidx = ek1;
			cbuf[ek1] = nnd;
			begk = (begk + 1) % N;
		}
		else if (endk < 0) {
			nnd->cbidx = begk;
			cbuf[begk] = nnd;
		}
		else {
			nnd->cbidx = ek1;
			cbuf[ek1] = nnd;
		}
		endk = ek1;

		return this;
	}
};
float CaculateMedian(float* ToCaculateArray, int Length);
#endif // _HFS_OSC_HPP_