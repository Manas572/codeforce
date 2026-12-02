import sys

def rec2(x,y):
    if x!=len(y):
        return -1
    v=filter(lambda z:z<0,y)
    v2=map(lambda z:z**4,v)
    return sum(v2)
    
def rec1(n):
    if n==0 :
        return []
    x=int(sys.stdin.readline())
    y=list(map(int,sys.stdin.readline().split()))
    ans=rec2(x,y)
    return [ans]+rec1(n-1)
    
    
def main():
    n=int(sys.stdin.readline())
    res=rec1(n)
    if res:
        print("\n".join(map(str,res)))   

if __name__=='__main__':
    main()