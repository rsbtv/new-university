#ifndef SUMMATOR_H
#define SUMMATOR_H


class summator
{
public:
    summator();
    ~summator();

    int *getMas_items() const;
    void setMas_items(int *value);

    int getKol();
    void setKol(int n_count);

    int sum();

private:
    int *mas_items=nullptr;
    int COUNT;
};

#endif // SUMMATOR_H
