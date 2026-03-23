-- List comprehension to create a list of squares from 1 to 10
testSquares :: [Int]
testSquares = [x * x | x <- [1..10]]

-- List comprehension with a filter to get even numbers from 1 to 20
testEvens :: [Int]
testEvens = [x | x <- [1..20], even x]

-- List comprehension to generate pairs of numbers (1 to 3) and (1 to 2)
testPairs :: [(Int, Int)]
testPairs = [(x, y) | x <- [1..3], y <- [1..2]]

-- List comprehension with filtering and transformation to create a list of odd numbers doubled
testOddDoubles :: [Int]
testOddDoubles = [x * 2 | x <- [1..10], odd x]

-- List comprehension with two input lists (a Cartesian product example)
-- testCartesianProduct :: [(Int, Char)]
-- testCartesianProduct = [(x, y) | x <- [1..3], y <- ['a'..'c']]

-- Main function to run all the tests
main :: IO ()
main = do
    putStrLn "Squares from 1 to 10:"
    print testSquares
    putStrLn "Even numbers from 1 to 20:"
    print testEvens
    putStrLn "Pairs (1 to 3) and (1 to 2):"
    print testPairs
    putStrLn "Odd numbers from 1 to 10 doubled:"
    print testOddDoubles
--    putStrLn "Cartesian product of [1..3] and ['a'..'c']:"
--    print testCartesianProduct

