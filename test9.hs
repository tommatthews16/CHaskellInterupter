func :: Int -> Bool
func x = mod x 2 == 0

filterOld :: (Int -> Bool) -> [Int] -> [Int]
filterOld f [] = []
filterOld f (x:xs) = 
    if f x then 
        x : filterOld f xs
    else 
        filterOld f xs

d :: Int -> Int
d x = 2 * x

main :: IO ()
main = do
    print filterOld func [1,2,3,4,5,6,7,8]
    print filter func [1,2,3,4,5,6,7,8]
    print map d [1,2,3,4,5,6,7,8]
    print map d filter func [1,2,3,4,5,6,7,8]
