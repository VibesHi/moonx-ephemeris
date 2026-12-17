#include <cmath>
#include <array>
#include <algorithm>
#include <vector>
#include <thread>
#include "src/moon/lunar_series.cpp"
using V=std::array<double,3>;
constexpr int n=1826250;
constexpr double tau=2*M_PI;
// Complex correlations in 50 blocks, or subtract a batch of fitted terms.
extern "C" void project(V* y,int m,double* freqs,V* out,bool subtract){
    std::vector<std::thread> threads;
    for(int id=0;id<3;id++)threads.emplace_back([=]{
        for(int j=0;j<m;j++){
            const double w=freqs[j]*tau/36525.,ca=cos(w),sa=sin(w);
            for(int k=id;k<50;k+=3){
                double a=(k*36525+.5-n*.5)*w, c=cos(a), s=sin(a);
                V sum{},sn{};
                auto row=out+j*(subtract?6:100);
                for(int i=k*36525;i<(k+1)*36525;i++){
                    if(subtract){
                        double x=(i+.5)*(2./n)-1;
                        for(int d=0;d<3;d++)
                            y[i][d]-=c*(row[0][d]+x*(row[1][d]+x*row[2][d]))+
                                     s*(row[3][d]+x*(row[4][d]+x*row[5][d]));
                    }else for(int d=0;d<3;d++){
                        sum[d]+=c*y[i][d];sn[d]+=s*y[i][d];
                    }
                    double b=c*ca-s*sa;s=s*ca+c*sa;c=b;
                }
                if(!subtract){row[2*k]=sum;row[2*k+1]=sn;}
            }
        }
    });
    for(auto& t:threads)t.join();
}
extern "C" void ile(int m,int* idx,double* coeff,V* y,bool subtract){
    using namespace mdc;
    std::vector<std::thread> threads;
    for(int id=0;id<3;id++)threads.emplace_back([=]{
        for(int i=id*n/3;i<(id+1)*n/3;i++){
            MoonContext z{};z.t=(i+.5)/36525.-40;Init(z,LunarArgumentCorrection(z.t));
            for(int j=0;j<m;j++){
                double c,s;int* p=idx+4*j;Term(z,p[0],p[1],p[2],p[3],c,s);
                auto q=coeff+(id*m+j)*5;
                if(subtract){
                    q=coeff+j*5;
                    y[i][0]-=q[0]*s;y[i][1]-=q[1]*s;y[i][2]-=q[2]*c;
                }else{
                    q[0]+=s*y[i][0];q[1]+=s*y[i][1];q[2]+=c*y[i][2];q[3]+=s*s;q[4]+=c*c;
                }
            }
        }
    });
    for(auto& t:threads)t.join();
}
