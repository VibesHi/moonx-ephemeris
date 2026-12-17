import numpy as np
def generate(rows,mode):
    if mode=='scalar':
        fields=','.join('{'+','.join(repr(float(x)) for x in r[1:])+'}' for r in rows)
        body='static constexpr double lines[][19]={'+fields+'};'
        call="""
        double result[3]={};
        for(const auto& r:lines){
            double z=kTwoPi*25*r[0]*u;
            for(int j=0;j<3;j++)
                result[j]+=cos(z)*(r[1+j]+u*(r[4+j]+u*r[7+j]))+
                           sin(z)*(r[10+j]+u*(r[13+j]+u*r[16+j]));
        }
        dl+=result[0];db+=result[1];dr+=result[2];
        """
        return body,call
    # Explicit SIMD in the experiment only. Two double-precision phase
    # reductions followed by four parallel polynomial evaluations.
    impl="""
using F4=float __attribute__((ext_vector_type(4)));
using D2=double __attribute__((ext_vector_type(2)));
using H4=_Float16 __attribute__((ext_vector_type(4)));
struct Line {
    D2 f,g;
    H4 c[6];
};
struct Pair {
    D2 f,g;
    H4 c[6],r[6];
};
static inline void waves(D2 f,D2 g,double u,F4& c,F4& s){
    D2 a=u*f,b=u*g;
    a-=__builtin_elementwise_roundeven(a);
    b-=__builtin_elementwise_roundeven(b);
    F4 z={(float)a.x,(float)a.y,(float)b.x,(float)b.y};
    F4 w=z*z;
    c=.99999944f+w*(-19.73903432f+w*(64.93061147f+w*(-85.29594601f+w*(58.91242234f+w*(-21.28277633f)))));
    s=z*(6.28318347f+w*(-41.34148026f+w*(81.59765525f+w*(-76.59489967f+w*(41.26979637f+w*(-12.37227203f))))));
}
static inline F4 sumLine(const H4* a,float x,F4 c,F4 s){
#define W(i) __builtin_convertvector(a[i],F4)
    return c*(W(0)+x*(W(1)+x*W(2)))+s*(W(3)+x*(W(4)+x*W(5)));
#undef W
}
static inline float total(F4 a){return (a.x+a.z)+(a.y+a.w);}
"""
    v=rows[:,2:].reshape(-1,6,3).copy()
    if mode=='compact':
        impl+="""
struct StaticLine { D2 f,g; H4 c[2]; };
struct StaticPair { D2 f,g; H4 c[2],r[2]; };
static inline F4 fixedLine(const H4* a,float,F4 c,F4 s){
    return c*__builtin_convertvector(a[0],F4)+s*__builtin_convertvector(a[1],F4);
}
"""
    groups={}
    for i,r in enumerate(v):
        key=tuple(np.nonzero(np.any(r!=0,axis=0))[0])
        const=mode=='compact' and np.linalg.norm(r[[1,2,4,5]]*[1,2,.55])<.005
        if const:r[[0,3]]+=r[[2,5]]/3
        groups.setdefault((key,const),[]).append(i)
    call=''
    def vector(v,form):
        return '{'+','.join(form(x) for x in v)+'}'
    for j,((key,const),indices) in enumerate(groups.items()):
        table=[]
        for i in range(0,len(indices),4):
            q=indices[i:i+4]
            f=np.zeros(4)
            f[:len(q)]=25*rows[q,1]
            a=np.zeros((6,3,4))
            a[:,:,:len(q)]=v[q].transpose(1,2,0)
            fields=[vector(t,lambda z:repr(float(z))) for t in (f[:2],f[2:])]
            if const:a=a[[0,3]]
            for k in key:
                fields.append(vector(a[:,k],lambda b:vector(b,lambda x:f'(_Float16){float(x):.10g}')))
            table.append('    {'+','.join(fields)+'}')
        assert len(key) in (1,2)
        struct='Pair' if len(key)==2 else 'Line'
        if const:struct='Static'+struct
        impl+=f'static constexpr {struct} kSet{j}[] = {{\n'+',\n'.join(table)+'\n};\n'
        call+=f'{{F4 p={{}},q={{}};\n#pragma clang loop unroll_count(2)\nfor(const auto& row:kSet{j}){{F4 c,s;waves(row.f,row.g,u,c,s);'
        var=['dl','db','dr']
        fun='fixedLine' if const else 'sumLine'
        for k,r,out in zip(key,['c','r'],['p','q']):
            call+=f'{out}+={fun}(row.{r},float(u),c,s);'
        call+='}'
        for k,out in zip(key,['p','q']):call+=f'{var[k]}+=total({out});'
        call+='}\n'
    return impl,call
