#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    int id;
    int supplierId;
    std::string name;
    double volumePerUnit;
    double pricePerUnit;
    int daysUntilExpiry;

public:
    Product(int id, int supplierId, const std::string& name, double volumePerUnit, double pricePerUnit, int daysUntilExpiry);

    int getId() const { return id; }
    int getSupplierId() const { return supplierId; }
    void setSupplierId(int val) { supplierId = val; }

    std::string getName() const { return name; }
    void setName(const std::string& val);

    double getVolumePerUnit() const { return volumePerUnit; }
    void setVolumePerUnit(double val);

    double getPricePerUnit() const { return pricePerUnit; }
    void setPricePerUnit(double val);

    int getDaysUntilExpiry() const { return daysUntilExpiry; }
    void setDaysUntilExpiry(int val) { daysUntilExpiry = val; }

    void EditProduct(int sId, const std::string& n, double vol, double price, int days);

    bool IsExpired() const { return daysUntilExpiry <= 0; }
    bool IsShortTerm() const { return daysUntilExpiry > 0 && daysUntilExpiry < 30; } // <-- ИЗМЕНЕНО
    bool IsLongTerm() const { return daysUntilExpiry >= 30; }

    void DisplayInfo() const;
};

#endif // PRODUCT_H