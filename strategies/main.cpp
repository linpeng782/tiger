#include "strategySample.h"
#include "SysContext.h"
#include <fstream>

#include "futurePrice.h"




int main(){

    std::string configStr = "./strategy.json";

       
    StrategySample* strategySample = new StrategySample(configStr);
    
    SysContext* sysContext = new SysContext(configStr);

    sysContext->Init(strategySample);

    sysContext->Start();

    printf("end!!!\n");

    

    // while (true) {
    //     sleep(1);
    // }


    return 0 ;
}