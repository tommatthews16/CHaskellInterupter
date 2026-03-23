takeList :: Int -> [Int] -> [Int]
takeList n [] = []
takeList n x = if n == length x then x else takeList n nit x

dropList :: Int -> [Int] -> [Int]
dropList n [] = []
dropList n x = if n == 0 then x else dropList (n - 1) tail x

splitList :: Int -> [Int] -> ([Int], [Int])
splitList n x = (takeList n x, dropList n x)

partition :: Int -> [Int] -> ([Int], [Int])
partition n x = ([y | y <- x, y <= n], [y | y <- x, y > n])

-- qsort :: [Int] -> [Int]
-- qsort [] = []
-- qsort (x:xs) =
--     let (smaller, greater) = partition x xs
--     in qsort smaller ++ [x] ++ qsort greater

main :: IO ()
main = do
    let takeListRes = takeList 2 [1,2,3,4,5]
    print(takeListRes)
    let dropListRes = dropList 2 [1,2,3,4,5]
    print(dropListRes)
    let splitListRes = splitList 4 [1,2,3,4,5,6]
    print(splitListRes)
    let sortListRes = qsort [9,8,7,6,5,4,3,2,1] -- [8,1,3,4,11,19]
    print(sortListRes)
    let sortListRes2 = qsort [8,1,3,4,11,19]
    print(sortListRes2)
