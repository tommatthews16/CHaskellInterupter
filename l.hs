fac :: Int -> Int
fac 0 = 0
fac x = fac (x)

main :: IO ()
main = do
    print (fac 2)
