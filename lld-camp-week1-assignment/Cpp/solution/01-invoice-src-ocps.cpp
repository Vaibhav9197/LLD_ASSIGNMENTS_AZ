// 01-invoice-srp-ocp.cpp
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

using namespace std;

struct LineItem {
    string sku;
    int quantity{0};
    double unitPrice{0.0};
};

class Subtotal {

    public :
 // pricing
    double subcal(const vector<LineItem>& items) {
        double subtotal = 0.0;
        for (auto& it : items) subtotal += it.unitPrice * it.quantity;
        return subtotal;
    }
};
class DiscountBase{
    public :
    virtual double discal(const map<string, double>& discounts, double subtotal) = 0;
    virtual ~DiscountBase() {}
};
class DiscountPercentoff : public DiscountBase {
    public :
        double discal(const map<string, double>& discounts, double subtotal) {
        double discount_total = 0.0;
        for (auto& kv : discounts) {
            const string& k = kv.first;
            double v = kv.second;
                discount_total += subtotal * (v / 100.0);
        }
        return discount_total;
    }
};

class DiscountFlatoff : public DiscountBase {
    public :
        double discal(const map<string, double>& discounts, double subtotal) {
        double discount_total = 0.0;
        for (auto& kv : discounts) {
            const string& k = kv.first;
            double v = kv.second;
                discount_total += v;
        }
        return discount_total;
    }
};
class DiscountFactory {
    public :
        double create_discount(DiscountBase &disc,const map<string, double>& discounts, double subtotal) {
            return disc.discal(discounts, subtotal);  
        }
};
class Tax {
    public :
        // tax inline
        double taxcal(double subtotal, double discount_total) {
            double tax = (subtotal - discount_total) * 0.18;
            return tax;
    
        }
};
class PdfGenerator {
    public :
    string generate(const vector<LineItem>& items, double subtotal, double discount_total, double tax, double grand) {
        ostringstream pdf;
        pdf << "INVOICE\n";
        
        for (auto& it : items) {
            pdf << it.sku << " x" << it.quantity << " @ " << it.unitPrice << "\n";
        }
        pdf << "Subtotal: " << subtotal << "\n"
            << "Discounts: " << discount_total << "\n"
            << "Tax: " << tax << "\n"
            << "Total: " << grand << "\n";
        return pdf.str();
    }
};

class EmailSenderBase {
    public:
    virtual void send_email(const string& email) = 0;
    virtual ~EmailSenderBase() {}
};

class EmailSenderImpl : public EmailSenderBase {
    public :
    void send_email(const string& email) override {
        if (!email.empty()) {
            cout << "[SMTP] Sending invoice to " << email << "...\n";
        }
    }
};

class SenderChannel {
    public :
    void send(EmailSenderBase &sender, const string& email) {
        sender.send_email(email);
    }
};
class InvoiceService {
public:
    string process(const vector<LineItem>& items,
                   const map<string, double>& discounts,
                   const string& email) {
        
        Subtotal sub;
        DiscountPercentoff percentdisc;
        DiscountFlatoff flatdisc;
        DiscountFactory disc_fact;
        Tax t;

        double subtotal = sub.subcal(items);
        double discount_total = disc_fact.create_discount(percentdisc, discounts, subtotal);   
        double tax = t.taxcal(subtotal, discount_total);
        double grand = subtotal - discount_total + tax;
        PdfGenerator pdf_gen;
        string pdf = pdf_gen.generate(items, subtotal, discount_total, tax, grand);
      
        // logging inline
        EmailSenderImpl sender;
        SenderChannel channel;
        channel.send(sender, email);

        return pdf;
        
    }

    // helper used by ad-hoc tests; also messy on purpose
    double computeTotal(const vector<LineItem>& items,
                        const map<string, double>& discounts) {
        string dummyEmail = "noreply@example.com";
        auto rendered = process(items, discounts, dummyEmail);
        auto pos = rendered.rfind("Total:");
        if (pos == string::npos) throw runtime_error("No total");
        auto line = rendered.substr(pos + 6);
        return stod(line);
    }
};

int main() {
    InvoiceService svc; 
    
    // Create items
    vector<LineItem> items = { {"ITEM-001", 3, 100.0}, {"ITEM-002", 1, 250.0} };
    map<string,double> discounts = { {"percent_off", 10.0} };
    cout << svc.process(items, discounts, "customer@example.com") << endl;
    return 0;
}
