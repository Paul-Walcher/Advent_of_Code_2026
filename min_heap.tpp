
namespace aoc{

  template<class T>
  void MinHeap<T>::decrease_capacity(){

    if (capacity_increase <= 1) return;

    unsigned int new_capacity = (capacity() >> 1U);
    capacity_increase--;

    elements.resize(new_capacity);

    if (heapsize > elements.size()) heapsize = elements.size();

  }

  template<class T>
  void MinHeap<T>::increase_capacity(){

    unsigned int new_capacity = (capacity() << 1U);
    capacity_increase++;

    elements.resize(new_capacity);

  }

  template<class T>
  void MinHeap<T>::swap(unsigned int i1, unsigned int i2){

    T* e1 = elements[i1];
    T* e2 = elements[i2];

    elements[i1] = e2;
    elements[i2] = e1;

  }

  template<class T>
  unsigned int MinHeap<T>::parent(unsigned int index){
    return (index - 1U) / 2U;
  }

  template<class T>
  unsigned int MinHeap<T>::left_child(unsigned int index){
    return (index * 2U) + 1U;
  }

  template<class T>
  unsigned int MinHeap<T>::right_child(unsigned int index){
    return ((index * 2U) + 2U);
  }

  template<class T>
  MinHeap<T>::MinHeap(){}

  template<class T>
  MinHeap<T>::MinHeap(const std::function<bool(const T&, const T&)>& compare_function){

    cmp = [=](const T& a, const T& b){return compare_function(a, b);};
  }

  template<class T>
  template<class iterator_t>
  MinHeap<T>::MinHeap(iterator_t begin, iterator_t end){

    while(begin != end){

      insert((*begin));
      begin++;
    }

  }

  template<class T>
  template<class iterator_t>
  MinHeap<T>::MinHeap(
                        iterator_t begin,
                        iterator_t end,
                        const std::function<bool(const T&, const T&)>& compare_function
                      ){

    cmp = [=](const T& a, const T& b){return compare_function(a, b);};

    while(begin != end){

      insert((*begin));
      begin++;
    }

  }

  template<class T>
  unsigned int MinHeap<T>::capacity() const {
    return (1U << (capacity_increase - 1U));
  }

  template<class T>
  unsigned int MinHeap<T>::size() const {
    return heapsize;
  }

  template<class T>
  void MinHeap<T>::set_compare_function(const std::function<bool(const T&, const T&)>& compare_function){
    cmp = [=](const T& a, const T& b){return compare_function(a, b);};
  }


  template<class T>
  void MinHeap<T>::insert(T& element){

    //checking if new space is needed
    if (heapsize >= elements.size()){
      increase_capacity();
    }

    elements[heapsize] = &element;

    unsigned int cindex = heapsize;

    while (cindex != 0 && cmp(*elements[cindex], *elements[parent(cindex)])){
      swap(parent(cindex), cindex);
      cindex = parent(cindex);
    }

    //increasing heapsize
    heapsize++;

  }

  template<class T>
  T& MinHeap<T>::pop(){

    if (heapsize == 0U){
      throw std::runtime_error("Pop was called while heap was empty!");
    }

    T* ret = elements[0];

    elements[0] = elements[heapsize - 1U];

    unsigned int cindex = 0;

    heapsize--;

    while (true){

      unsigned int lindex = left_child(cindex);
      unsigned int rindex = right_child(cindex);

      unsigned int next_cindex = cindex;

      T* celement = elements[cindex];

      if (lindex < heapsize){

        T* lelement = elements[lindex];

        if (cmp(*lelement, *celement)){

          next_cindex = lindex;
          celement = lelement;

        }

      }

      if (rindex < heapsize){

        T* relement = elements[rindex];

        if (cmp(*relement, *celement)){

          next_cindex = rindex;
          celement = relement;
        }

      }

      if (cindex == next_cindex) break;
      else{
        swap(cindex, next_cindex);
        cindex = next_cindex;
      }


    }

    if (capacity() > 1U && heapsize < (capacity() / 2U)){
      decrease_capacity();
    }

    elements[heapsize] = nullptr;
    return (*ret);
  }


  template<class T>
  void MinHeap<T>::clear(){

    elements.clear();

    capacity_increase = 1U;
    heapsize = 0;
  }

  template<class T>
  bool MinHeap<T>::empty() const {
    return (heapsize == 0);
  }


  template<class T>
  std::string to_string(const MinHeap<T>& M){

    std::stringstream s;

    for(int i = 0; i < M.heapsize; i++){
      s << (*M.elements[i]);
      s << ", ";
    }

    return s.str();
  }
}


template<class T>
std::ostream& operator<<(std::ostream& cout, const aoc::MinHeap<T>& heap){

  cout << aoc::to_string(heap);
  return cout;
}
