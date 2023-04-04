/*!
 * A simple header file for unifying classification of the current tool being used in the editor
 *
 * \author Joren Larm
 * \date 4/3/2023
*/

#ifndef TOOLSENUM_H
#define TOOLSENUM_H

/*!
 * \brief The ToolsEnum class Exists to provide a shared enum for tools
 */
class ToolsEnum
{
public:
    /*!
     * \brief The Tools enum pencilTool -> The Tool for pixel-wise drawing, eraserTool -> The Tool for pixel-wise erasing
     */
    enum Tools {pencilTool, eraserTool};
};


#endif // TOOLSENUM_H
