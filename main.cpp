#include <iostream>
#include <cstring>

// class object
/* the usefull size of struct is 13, but the real is only 16*/
struct Bureau 
{ 
    size_t prog_qty;
    uint32_t math_qty; 
    uint8_t head_qty; 
    float salary_sum; 
};

size_t pack(Bureau const * const Bureaus, size_t BureauCount, uint8_t * const buffer, size_t bufferSize) {
    size_t offset = 0;

    for (size_t i = 0; i < BureauCount; ++i) {
        
        if ((offset + sizeof(Bureau::prog_qty) > bufferSize) || (offset + sizeof(Bureau::prog_qty) < offset))
            return offset;
        std::memcpy(buffer + offset, &Bureaus[i].prog_qty, sizeof(Bureau::prog_qty));
        offset += sizeof(Bureau::prog_qty);
        
        if (offset + sizeof(Bureau::math_qty) > bufferSize) 
            return offset;
        std::memcpy(buffer + offset, &Bureaus[i].math_qty, sizeof(Bureau::math_qty));
        offset += sizeof(Bureau::math_qty);
    
        if (offset + sizeof(Bureau::head_qty) > bufferSize) 
            return offset;
        std::memcpy(buffer + offset, &Bureaus[i].head_qty, sizeof(Bureau::head_qty));
        offset += sizeof(Bureau::head_qty);
    
        if (offset + sizeof(Bureau::salary_sum) > bufferSize) 
            return offset;
        std::memcpy(buffer + offset, &Bureaus[i].salary_sum, sizeof(Bureau::salary_sum));
        offset += sizeof(Bureau::salary_sum);
    }

    return offset;
}

size_t unpack(Bureau * const Bureaus, size_t MaxBureauCount, uint8_t const * const buffer, size_t bufferSize){
    size_t offset = 0;
    size_t BureauCount = 0;
    while( (offset < bufferSize) && (BureauCount < MaxBureauCount )){

        if (offset + sizeof(Bureau::prog_qty) > bufferSize) 
            return BureauCount;
        std::memcpy(&Bureaus[BureauCount].prog_qty, buffer + offset, sizeof(Bureau::prog_qty));
        offset += sizeof(Bureau::prog_qty);
        
        if (offset + sizeof(Bureau::math_qty) > bufferSize) 
            return BureauCount;
        std::memcpy(&Bureaus[BureauCount].math_qty, buffer + offset, sizeof(Bureau::math_qty));
        offset += sizeof(Bureau::math_qty);
    
        if (offset + sizeof(Bureau::head_qty) > bufferSize) 
            return BureauCount;
        std::memcpy(&Bureaus[BureauCount].head_qty, buffer + offset, sizeof(Bureau::head_qty));
        offset += sizeof(Bureau::head_qty);
    
        if (offset + sizeof(Bureau::salary_sum) > bufferSize) 
            return BureauCount;
        std::memcpy(&Bureaus[BureauCount].salary_sum, buffer + offset, sizeof(Bureau::salary_sum));
        offset += sizeof(Bureau::salary_sum);

        ++BureauCount;
    }
    return BureauCount;
}

// class writer/reader
struct HardMemInterface
{
    HardMemInterface() :is_opened(false) {
    };
    virtual ~HardMemInterface() {
        close();    // we dont need is_oepened = false, but it seems better than if (!is_opened) deinit;
    }
    virtual bool init() {
        return true;
    }
    virtual void deinit() {
    }
    virtual bool write(Bureau const * const bureaus) = 0;
    virtual bool read(Bureau * const bureaus) = 0;
    void close() {
        if (is_opened)
            deinit();
        is_opened = false; 
    }
    void open()
    {
        if (is_opened)
            close();
        is_opened = init();
    }

    bool isOpened() const { 
        return is_opened; 
    }
private:
    bool is_opened = false;   
};

// uint16_t calculate_cs(const Bureau* bureaus, size_t qty)
uint32_t calculate_cs(Bureau const * const bureaus, size_t count)
{
    uint32_t cs = 0;
    for (size_t i = 0; i < count; ++i)
    {
        cs += 
            bureaus[i].prog_qty + 
            bureaus[i].math_qty + 
            bureaus[i].head_qty + 
            bureaus[i].salary_sum;
    
    }

    return cs;
}


void write()
{

}

int main()
{

    Bureau bureaus[2] = { {10, 20, 3, 4000.16}, {15, 25, 4, 5000.0} };
    Bureau bureaus2[2] = { {25, 30, 4, 3000.0}, {17, 15, 1, 1000.0} };
    uint8_t buffer[100];
    size_t offset;
    size_t bureausCount;

    offset = pack(bureaus, 2, buffer, 11);
    std::cout << "Packed size: " << offset << std::endl;
    bureausCount = unpack(bureaus2, 2, buffer, offset -1);

    std::cout << "Unpacked data (" << bureausCount << ") " << std::endl;
    for (size_t i = 0; i < 2; ++i){
        std::cout << "Bureau " << i << ": " 
                  << bureaus2[i].prog_qty << ", "
                  << bureaus2[i].math_qty << ", "
                  << (int)bureaus2[i].head_qty << ", "
                  << bureaus2[i].salary_sum << std::endl;
    }
    return 0;
}