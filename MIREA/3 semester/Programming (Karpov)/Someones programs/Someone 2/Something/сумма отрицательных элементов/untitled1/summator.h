#ifndef SUMMATOR_H
#define SUMMATOR_H
#define COUNT 10

class summator
{
public:
    summator();

    int *getMas_items() const;
    void setMas_items(int *value);

    int sum();

private:
    int *mas_items=nullptr;
};

#endif // SUMMATOR_H
