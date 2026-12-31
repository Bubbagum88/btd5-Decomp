#!/usr/bin/env python3
"""Turn the public 2009 ticpp.h into the slightly newer one Monkey City was built with.

    python3 -I ticpp_mc.py <dir with the original ticpp.h, tinyxml.h, ...> <libnative.so>

Rewrites ticpp.h in place (once). What the game shows of its version:
- GetAttribute throws "Attribute '<name>' does not exist" (0x847414), not a fixed text.
- the exceptions hold __LINE__: 188 in FromString, 770 in IterateFirst (seen in BTD5 0x7d7668), 1653 in GetText,
  1786 in GetAttribute, 1753 in the one that returns the value (BTD5 0x7d46e8).
- they also hold __FILE__, the developer's path; it's read from the game's binary.
"""
import os, re, sys

OLD = """				if ( throwIfNotFound )
				{
					TICPPTHROW( "Attribute does not exist" );
				}
				else
"""
NEW = """				if ( throwIfNotFound )
				{
					const std::string error( std::string( "Attribute '" ) + name + std::string( "' does not exist" ) );
#line 1786
					TICPPTHROW( error );
				}
				else
"""
OLD_VALUE = """				if ( throwIfNotFound )
				{
					TICPPTHROW( "Attribute does not exist" );
				}
			}
"""
NEW_VALUE = """				if ( throwIfNotFound )
				{
					const std::string error( std::string( "Attribute '" ) + name + std::string( "' does not exist" ) );
#line 1753
					TICPPTHROW( error );
				}
			}
"""
TEXT = """				if ( throwIfNotFound )
				{
					TICPPTHROW( "Text does not exists in the current element" );
				}
				else
"""
FROM = """				TICPPTHROW( "Could not convert \\"" << temp << "\\" to target type" );
"""


ITERATE = '''			TICPPTHROW( "Attributes can only be iterated with Elements." )
'''


def main():
    path = os.path.join(sys.argv[1], 'ticpp.h')
    text = open(path, encoding='latin-1').read().replace('\r\n', '\n')
    if text.startswith('#line'):
        return
    for old, new in ((OLD, NEW), (OLD_VALUE, NEW_VALUE), (TEXT, TEXT.replace('\t\t\t\t\tTICPP', '#line 1653\n\t\t\t\t\tTICPP')),
                     (FROM, '#line 188\n' + FROM), (ITERATE, '#line 770\n' + ITERATE)):
        if text.count(old) != 1:
            sys.exit('unexpected ticpp.h: is it the 2009 version?')
        text = text.replace(old, new)
    path_in_game = re.search(rb'\.?/[^\0]*/TinyXML\+\+/ticpp\.h', open(sys.argv[2], 'rb').read())
    with open(path, 'w', encoding='latin-1') as f:
        f.write('#line 1 "%s"\n%s' % (path_in_game.group().decode(), text))


main()
